// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <cstring>
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include <atomic>
#include <ctype.h>
#include <pshpack1.h>
#include <poppack.h>
#include <utility>
#include <time.h>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x141a03010
namespace ns_hkbInternal_hks_fixedheapdestroy {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_dlmalloc_hks_destroy_mspace(void);

void hkbInternal_hks_fixedheapdestroy(int64_t argument1)
{
  uint64_t UNRECOVERED_JUMPTABLE;

  uint64_t value1;
  uint64_t value2;
  uint64_t value3;

  UNRECOVERED_JUMPTABLE = *(uint64_t *)(argument1 + 0x390);
  value1 = *(uint64_t *)(argument1 + 0x398);
  value2 = *(uint64_t *)(argument1 + 0x3a0);
  value3 = *(uint64_t *)(argument1 + 0x3b0);
  hkbInternal_hks_dlmalloc_hks_destroy_mspace();
                     ((Callback4V)(UNRECOVERED_JUMPTABLE))((uint64_t)(value1), (uint64_t)(value2), (uint64_t)(value3), (uint64_t)(0));
  return;
}
}   // namespace ns_hkbInternal_hks_fixedheapdestroy

// @f4 0x141a03080
namespace ns_hkbInternal_hks_fixedheapallocator {
struct State
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t usedAmount;
    uint64_t limit;
    uint64_t unk3b8;
    uint32_t percent;
    uint32_t unk3c4;
    void (*callback)(State*, uint64_t, uint64_t);
};

void hkbInternal_hks_dlmalloc_hks_mspace_free(State* state);
void* hkbInternal_hks_dlmalloc_hks_mspace_realloc(State* state, void* tag, uint64_t amount);

void* hkbInternal_hks_fixedheapallocator(State* state, void* tag, uint64_t oldValue, uint64_t newValue)
{
    if (newValue == 0) {
        hkbInternal_hks_dlmalloc_hks_mspace_free(state);
        state->usedAmount -= oldValue;
        return 0;
    }

    void* result = hkbInternal_hks_dlmalloc_hks_mspace_realloc(state, tag, newValue);
    if (result != 0) {
        uint64_t limit = state->limit;
        uint32_t percent = state->percent;
        state->usedAmount += newValue - oldValue;
        uint64_t used = state->usedAmount;
        if (used > limit * percent / 100)
            state->callback(state, used, limit);
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_fixedheapallocator

// @f4 0x141a03140
namespace ns_hkbInternal_hks_HksGcWeights_initialize {
struct Object;

struct Object
{
    int m0; // +0x0
    int m4; // +0x4
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    int m2c; // +0x2c
};


void hkbInternal_hks_HksGcWeights_initialize(Object* apArg1)
{
    apArg1->m0 = 0x3c;
    apArg1->m4 = 0x54;
    apArg1->m8 = 0x78;
    apArg1->mc = 0x18;
    apArg1->m10 = 0x3c;
    apArg1->m14 = 0xc;
    apArg1->m18 = 3;
    apArg1->m1c = 4;
    apArg1->m20 = 4;
    apArg1->m24 = 4;
    apArg1->m28 = 0xc0;
    apArg1->m2c = 0xc;
}
}   // namespace ns_hkbInternal_hks_HksGcWeights_initialize

// @f4 0x141a031a0
namespace ns_hkbInternal_hks_HksGcWeights_calculateScale {
int hkbInternal_hks_HksGcWeights_calculateScale(int *argument1)
{
  return (argument1[0xb] + argument1[10] + argument1[9] + argument1[8] + argument1[7] + argument1[6] +
          argument1[5] + argument1[4] + argument1[3] + argument1[2] + argument1[1] + *argument1) / 0x33;
}
}   // namespace ns_hkbInternal_hks_HksGcWeights_calculateScale

// @f4 0x141a031f0
namespace ns_hkbInternal_lua_atpanic {
void hkbInternal_hksi_lua_atpanic();

void hkbInternal_lua_atpanic(void)
{
    hkbInternal_hksi_lua_atpanic();
    return;
}
}   // namespace ns_hkbInternal_lua_atpanic

// @f4 0x141a03200
namespace ns_hkbInternal_lua_call {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_call(lua_State* s, int nargs, int nresults);

    // src: PC_PDB_2019 0x141a03200
    void lua_call(lua_State* s, int nargs, int nresults)
    {
        hksi_lua_call(s, nargs, nresults);
    }
}
}   // namespace ns_hkbInternal_lua_call

// @f4 0x141a03210
namespace ns_hkbInternal_lua_close {
struct Container;

struct Inner;

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    Inner* inner;
};

struct Inner
{
    void (*unk00)(void* arg, Inner* self, int code, int flags);
    void* unk08;
    uint8_t unk10[0x48];
    uint8_t unk58;
    uint8_t unk59[0x14f];
    uint8_t unk1a8[0x30];
    void* unk1d8;
    uint8_t unk1e0[2];
    uint16_t unk1e2;
    uint8_t unk1e4[0x3a4];
    void* unk588;
    int32_t unk590;
};

void hkbInternal_hksi_hks_dumpstats(Object* object);
void hkbInternal_LuaPlus_LuaObject_Reset(void* item);
void hkbInternal_hks_GarbageCollector_shutdown(void* part);
void hkbInternal_hks_MemoryManager_release(Inner* inner, void* data, uint64_t flags, int count);
void hkbInternal_hks_StringTable_shutdown(void* part, Object* object);
void hkbInternal_hks_MemoryManager_shutdown(Container*);

void hkbInternal_lua_close(Object* object)
{
    object->inner->unk590 = -1;
    hkbInternal_hksi_hks_dumpstats(object);

    void* item = object->inner->unk588;
    while (item != 0)
    {
        hkbInternal_LuaPlus_LuaObject_Reset(item);
        item = object->inner->unk588;
    }

    hkbInternal_hks_GarbageCollector_shutdown(&object->inner->unk58);

    hkbInternal_hks_MemoryManager_release(object->inner, object->inner->unk1d8, (uint64_t)object->inner->unk1e2 << 3, 0x13);

    Inner* inner = object->inner;
    hkbInternal_hks_StringTable_shutdown(&inner->unk1a8, object);

    void* arg = inner->unk08;
    void (*callback)(void*, Inner*, int, int) = inner->unk00;
    hkbInternal_hks_MemoryManager_shutdown(reinterpret_cast<Container*>(inner));
    return callback(arg, inner, 0x5a8, 0);
}
}   // namespace ns_hkbInternal_lua_close

// @f4 0x141a032e0
namespace ns_hkbInternal_lua_concat {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_concat(lua_State* s, int n);

    // src: PC_PDB_2019 0x141a032e0
    void lua_concat(lua_State* s, int n)
    {
        hksi_lua_concat(s, n);
    }
}
}   // namespace ns_hkbInternal_lua_concat

// @f4 0x141a032f0
namespace ns_hkbInternal_lua_cpcall {
void hkbInternal_hksi_lua_cpcall();

void hkbInternal_lua_cpcall(void)
{
    hkbInternal_hksi_lua_cpcall();
    return;
}
}   // namespace ns_hkbInternal_lua_cpcall

// @f4 0x141a03300
namespace ns_hkbInternal_lua_createtable {
namespace hkbInternal
{
    struct lua_State;
    void hksi_lua_createtable(lua_State* s, int narr, int nrec);

    // src: PC_PDB_2019 0x141a03300
    void lua_createtable(lua_State* s, int narr, int nrec)
    {
        hksi_lua_createtable(s, narr, nrec);
    }
}
}   // namespace ns_hkbInternal_lua_createtable

// @f4 0x141a03310
namespace ns_hkbInternal_lua_dump {
void hkbInternal_hksi_hks_dump(void*, void*, void*, int);

void hkbInternal_lua_dump(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hksi_hks_dump(apArg1, apArg2, apArg3, 0);
}
}   // namespace ns_hkbInternal_lua_dump

// @f4 0x141a03320
namespace ns_hkbInternal_lua_error {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_error(lua_State* s);

    // src: PC_PDB_2019 0x141a03320
    int lua_error(lua_State* s)
    {
        return hksi_lua_error(s);
    }
}
}   // namespace ns_hkbInternal_lua_error

// @f4 0x141a03330
namespace ns_hkbInternal_lua_gc {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_gc(lua_State* s, int what, int data);

    // src: PC_PDB_2019 0x141a03330
    int lua_gc(lua_State* s, int what, int data)
    {
        return hksi_lua_gc(s, what, data);
    }
}
}   // namespace ns_hkbInternal_lua_gc

// @f4 0x141a03340
namespace ns_hkbInternal_lua_getallocf {
void hkbInternal_hksi_lua_getallocf();

void hkbInternal_lua_getallocf(void)
{
    hkbInternal_hksi_lua_getallocf();
    return;
}
}   // namespace ns_hkbInternal_lua_getallocf

// @f4 0x141a03350
namespace ns_hkbInternal_lua_load {
void hkbInternal_hksi_lua_load();

void hkbInternal_lua_load(void)
{
    hkbInternal_hksi_lua_load();
    return;
}
}   // namespace ns_hkbInternal_lua_load

// @f4 0x141a03360
namespace ns_hkbInternal_lua_newstate {
struct Context
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

void hkbInternal_HksStateSettings_ctor(Context* context);
void hkbInternal_hksi_hks_newstate(Context* context);

void hkbInternal_lua_newstate(void* first, void* second)
{
    Context context;
    hkbInternal_HksStateSettings_ctor(&context);
    context.unk08 = first;
    context.unk10 = second;
    hkbInternal_hksi_hks_newstate(&context);
}
}   // namespace ns_hkbInternal_lua_newstate

// @f4 0x141a033b0
namespace ns_hkbInternal_lua_newthread {
namespace hkbInternal
{
    struct lua_State;
    lua_State* hksi_lua_newthread(lua_State* s);

    // src: PC_PDB_2019 0x141a033b0
    lua_State* lua_newthread(lua_State* s)
    {
        return hksi_lua_newthread(s);
    }
}
}   // namespace ns_hkbInternal_lua_newthread

// @f4 0x141a033c0
namespace ns_hkbInternal_lua_newuserdata {
namespace hkbInternal
{
    struct lua_State;
    void* hksi_lua_newuserdata(lua_State* s, size_t size);

    // src: PC_PDB_2019 0x141a033c0
    void* lua_newuserdata(lua_State* s, size_t size)
    {
        return hksi_lua_newuserdata(s, size);
    }
}
}   // namespace ns_hkbInternal_lua_newuserdata

// @f4 0x141a033d0
namespace ns_hkbInternal_lua_pcall {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

    // src: PC_PDB_2019 0x141a033d0
    int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc)
    {
        return hksi_lua_pcall(s, nargs, nresults, errfunc);
    }
}
}   // namespace ns_hkbInternal_lua_pcall

// @f4 0x141a033e0
namespace ns_hkbInternal_lua_pushfstring {
// src: PC_PDB_2019 0x141a033e0

namespace hkbInternal
{
    struct lua_State
    {
    };

    // The formatter that takes a prepared argument list.
    const char* hksi_lua_pushvfstring(lua_State* L, const char* pfmt, char* args);

    // src: PC_PDB_2019 0x141a033e0
    char const* lua_pushfstring(lua_State* L, char const* pfmt, ...)
    {
        va_list args;
        va_start(args, pfmt);
        const char* result = hksi_lua_pushvfstring(L, pfmt, args);
        va_end(args);
        return result;
    }
}
}   // namespace ns_hkbInternal_lua_pushfstring

// @f4 0x141a03410
namespace ns_hkbInternal_lua_pushvfstring {
void hkbInternal_hksi_lua_pushvfstring();

void hkbInternal_lua_pushvfstring(void)
{
    hkbInternal_hksi_lua_pushvfstring();
    return;
}
}   // namespace ns_hkbInternal_lua_pushvfstring

// @f4 0x141a03420
namespace ns_hkbInternal_lua_resume {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_resume(lua_State* s, int narg);

    // src: PC_PDB_2019 0x141a03420
    int lua_resume(lua_State* s, int narg)
    {
        return hksi_lua_resume(s, narg);
    }
}
}   // namespace ns_hkbInternal_lua_resume

// @f4 0x141a03430
namespace ns_hkbInternal_lua_setallocf {
void hkbInternal_hksi_lua_setallocf();

void hkbInternal_lua_setallocf(void)
{
    hkbInternal_hksi_lua_setallocf();
    return;
}
}   // namespace ns_hkbInternal_lua_setallocf

// @f4 0x141a03440
namespace ns_hkbInternal_lua_typename {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_typename(lua_State* s, int tp);

    // src: PC_PDB_2019 0x141a03440
    const char* lua_typename(lua_State* s, int tp)
    {
        return hksi_lua_typename(s, tp);
    }
}
}   // namespace ns_hkbInternal_lua_typename

// @f4 0x141a03450
namespace ns_hkbInternal_lua_yield {
namespace hkbInternal
{
    struct lua_State;
    int hksi_lua_yield(lua_State* s, int nresults);

    // src: PC_PDB_2019 0x141a03450
    int lua_yield(lua_State* s, int nresults)
    {
        return hksi_lua_yield(s, nresults);
    }
}
}   // namespace ns_hkbInternal_lua_yield

// @f4 0x141a03460
namespace ns_hkbInternal_hks_pushnamedcclosure {
void hkbInternal_hksi_hks_pushnamedcclosure();

void hkbInternal_hks_pushnamedcclosure(void)
{
    hkbInternal_hksi_hks_pushnamedcclosure();
    return;
}
}   // namespace ns_hkbInternal_hks_pushnamedcclosure

// @f4 0x141a03470
namespace ns_hkbInternal_hks_profile {
struct Obj
{
    void hkbInternal_hks_profile();
};

void Obj::hkbInternal_hks_profile()
{
}
}   // namespace ns_hkbInternal_hks_profile

// @f4 0x141a03480
namespace ns_hkbInternal_hks_dump {
void hkbInternal_hksi_hks_dump();

void hkbInternal_hks_dump(void)
{
    hkbInternal_hksi_hks_dump();
    return;
}
}   // namespace ns_hkbInternal_hks_dump

// @f4 0x141a03490
namespace ns_hkbInternal_hks_dumpstats {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_dumpstats(lua_State* s);

    // src: PC_PDB_2019 0x141a03490
    void hks_dumpstats(lua_State* s)
    {
        hksi_hks_dumpstats(s);
    }
}
}   // namespace ns_hkbInternal_hks_dumpstats

// @f4 0x141a034a0
namespace ns_hkbInternal_hks_tick {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The script VM tick is stubbed out.
// src: PC_PDB_2019 0x141a034a0
void hks_tick(lua_State* s)
{
}

}
}   // namespace ns_hkbInternal_hks_tick

// @f4 0x141a034b0
namespace ns_hkbInternal_hks_load {
void hkbInternal_hksi_hks_load();

void hkbInternal_hks_load(void)
{
    hkbInternal_hksi_hks_load();
    return;
}
}   // namespace ns_hkbInternal_hks_load

// @f4 0x141a034c0
namespace ns_hkbInternal_hks_newstate {
void hkbInternal_hksi_hks_newstate();

void hkbInternal_hks_newstate(void)
{
    hkbInternal_hksi_hks_newstate();
    return;
}
}   // namespace ns_hkbInternal_hks_newstate

// @f4 0x141a034d0
namespace ns_hkbInternal_hks_setname {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_setname(lua_State* s, const char* name);

    // src: PC_PDB_2019 0x141a034d0
    void hks_setname(lua_State* s, const char* name)
    {
        hksi_hks_setname(s, name);
    }
}
}   // namespace ns_hkbInternal_hks_setname

// @f4 0x141a034e0
namespace ns_hkbInternal_hks_getname {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_hks_getname(lua_State* s);

    // src: PC_PDB_2019 0x141a034e0
    const char* hks_getname(lua_State* s)
    {
        return hksi_hks_getname(s);
    }
}
}   // namespace ns_hkbInternal_hks_getname

// @f4 0x141a034f0
namespace ns_hkbInternal_hks_graphheap {
void hkbInternal_hksi_hks_graphheap();

void hkbInternal_hks_graphheap(void)
{
    hkbInternal_hksi_hks_graphheap();
    return;
}
}   // namespace ns_hkbInternal_hks_graphheap

// @f4 0x141a03500
namespace ns_hkbInternal_hks_memorystats {
namespace hkbInternal
{
    struct lua_State;
    void hksi_hks_memorystats(lua_State* s, char const* filename);

    // src: PC_PDB_2019 0x141a03500
    void hks_memorystats(lua_State* s, char const* filename)
    {
        hksi_hks_memorystats(s, filename);
    }
}
}   // namespace ns_hkbInternal_hks_memorystats

// @f4 0x141a03510
namespace ns_hkbInternal_lua_gethook {
void hkbInternal_hksi_lua_gethook();

void hkbInternal_lua_gethook(void)
{
    hkbInternal_hksi_lua_gethook();
    return;
}
}   // namespace ns_hkbInternal_lua_gethook

// @f4 0x141a03520
namespace ns_hkbInternal_lua_gethookcount {
void hkbInternal_hksi_lua_gethookcount();

void hkbInternal_lua_gethookcount(void)
{
    hkbInternal_hksi_lua_gethookcount();
    return;
}
}   // namespace ns_hkbInternal_lua_gethookcount

// @f4 0x141a03530
namespace ns_hkbInternal_lua_gethookmask {
void hkbInternal_hksi_lua_gethookmask();

void hkbInternal_lua_gethookmask(void)
{
    hkbInternal_hksi_lua_gethookmask();
    return;
}
}   // namespace ns_hkbInternal_lua_gethookmask

// @f4 0x141a03540
namespace ns_hkbInternal_lua_sethook {
void hkbInternal_hksi_lua_sethook();

void hkbInternal_lua_sethook(void)
{
    hkbInternal_hksi_lua_sethook();
    return;
}
}   // namespace ns_hkbInternal_lua_sethook

// @f4 0x141a03550
namespace ns_hkbInternal_lua_getinfo {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

    // src: PC_PDB_2019 0x141a03550
    int lua_getinfo(lua_State* s, const char* what, lua_Debug* ar)
    {
        return hksi_lua_getinfo(s, what, ar);
    }
}
}   // namespace ns_hkbInternal_lua_getinfo

// @f4 0x141a03560
namespace ns_hkbInternal_lua_getlocal {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    const char* hksi_lua_getlocal(lua_State* s, lua_Debug* ar, int n);

    // src: PC_PDB_2019 0x141a03560
    const char* lua_getlocal(lua_State* s, lua_Debug* ar, int n)
    {
        return hksi_lua_getlocal(s, ar, n);
    }
}
}   // namespace ns_hkbInternal_lua_getlocal

// @f4 0x141a03570
namespace ns_hkbInternal_lua_getstack {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);

    // src: PC_PDB_2019 0x141a03570
    int lua_getstack(lua_State* s, int level, lua_Debug* ar)
    {
        return hksi_lua_getstack(s, level, ar);
    }
}
}   // namespace ns_hkbInternal_lua_getstack

// @f4 0x141a03580
namespace ns_hkbInternal_lua_getupvalue {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_getupvalue(lua_State* s, int funcindex, int n);

    // src: PC_PDB_2019 0x141a03580
    const char* lua_getupvalue(lua_State* s, int funcindex, int n)
    {
        return hksi_lua_getupvalue(s, funcindex, n);
    }
}
}   // namespace ns_hkbInternal_lua_getupvalue

// @f4 0x141a03590
namespace ns_hkbInternal_lua_setlocal {
namespace hkbInternal
{
    struct lua_State;
    struct lua_Debug;
    const char* hksi_lua_setlocal(lua_State* s, lua_Debug* ar, int n);

    // src: PC_PDB_2019 0x141a03590
    const char* lua_setlocal(lua_State* s, lua_Debug* ar, int n)
    {
        return hksi_lua_setlocal(s, ar, n);
    }
}
}   // namespace ns_hkbInternal_lua_setlocal

// @f4 0x141a035a0
namespace ns_hkbInternal_lua_setupvalue {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_lua_setupvalue(lua_State* s, int funcindex, int n);

    // src: PC_PDB_2019 0x141a035a0
    const char* lua_setupvalue(lua_State* s, int funcindex, int n)
    {
        return hksi_lua_setupvalue(s, funcindex, n);
    }
}
}   // namespace ns_hkbInternal_lua_setupvalue

// @f4 0x141a035b0
namespace ns_hkbInternal_hks_error {
void hkbInternal_hksi_hks_error();

void hkbInternal_hks_error(void)
{
    hkbInternal_hksi_hks_error();
    return;
}
}   // namespace ns_hkbInternal_hks_error

// @f4 0x141a035c0
namespace ns_hkbInternal_hks_pushcclosure {
void hkbInternal_hksi_hks_pushcclosure();

void hkbInternal_hks_pushcclosure(void)
{
    hkbInternal_hksi_hks_pushcclosure();
    return;
}
}   // namespace ns_hkbInternal_hks_pushcclosure

// @f4 0x141a035d0
namespace ns_hkbInternal_hks_setfname {
void hkbInternal_hksi_hks_setfname();

void hkbInternal_hks_setfname(void)
{
    hkbInternal_hksi_hks_setfname();
    return;
}
}   // namespace ns_hkbInternal_hks_setfname

// @f4 0x141a035e0
namespace ns_hkbInternal_hks_setgcweights {
void hkbInternal_hksi_hks_setgcweights();

void hkbInternal_hks_setgcweights(void)
{
    hkbInternal_hksi_hks_setgcweights();
    return;
}
}   // namespace ns_hkbInternal_hks_setgcweights

// @f4 0x141a035f0
namespace ns_hkbInternal_hks_getgcweights {
void hkbInternal_hksi_hks_getgcweights();

void hkbInternal_hks_getgcweights(void)
{
    hkbInternal_hksi_hks_getgcweights();
    return;
}
}   // namespace ns_hkbInternal_hks_getgcweights

// @f4 0x141a03600
namespace ns_hkbInternal_hks_debugprint {
void hkbInternal_hksi_hks_debugprint();

void hkbInternal_hks_debugprint(void)
{
    hkbInternal_hksi_hks_debugprint();
    return;
}
}   // namespace ns_hkbInternal_hks_debugprint

// @f4 0x141a03610
namespace ns_hkbInternal_hks_debugbreakpoint {
void hkbInternal_hksi_hks_debugbreakpoint();

void hkbInternal_hks_debugbreakpoint(void)
{
    hkbInternal_hksi_hks_debugbreakpoint();
    return;
}
}   // namespace ns_hkbInternal_hks_debugbreakpoint

// @f4 0x141a03620
namespace ns_hkbInternal_hks_structname {
void hkbInternal_hksi_hks_structname();

void hkbInternal_hks_structname(void)
{
    hkbInternal_hksi_hks_structname();
    return;
}
}   // namespace ns_hkbInternal_hks_structname

// @f4 0x141a03630
namespace ns_hkbInternal_hks_structid {
void hkbInternal_hksi_hks_structid();

void hkbInternal_hks_structid(void)
{
    hkbInternal_hksi_hks_structid();
    return;
}
}   // namespace ns_hkbInternal_hks_structid

// @f4 0x141a03640
namespace ns_hkbInternal_hks_newstruct {
void hkbInternal_hksi_hks_newstruct();

void hkbInternal_hks_newstruct(void)
{
    hkbInternal_hksi_hks_newstruct();
    return;
}
}   // namespace ns_hkbInternal_hks_newstruct

// @f4 0x141a03650
namespace ns_hkbInternal_hksL_checkstruct {
void hkbInternal_hksi_hksL_checkstruct();

void hkbInternal_hksL_checkstruct(void)
{
    hkbInternal_hksi_hksL_checkstruct();
    return;
}
}   // namespace ns_hkbInternal_hksL_checkstruct

// @f4 0x141a03660
namespace ns_hkbInternal_hks_combine {
void hkbInternal_hksi_hks_combine();

void hkbInternal_hks_combine(void)
{
    hkbInternal_hksi_hks_combine();
    return;
}
}   // namespace ns_hkbInternal_hks_combine

// @f4 0x141a03670
namespace ns_hkbInternal_hksi_lua_atpanic {
uint64_t hkbInternal_hksi_lua_atpanic(int64_t argument1,uint64_t argument2)
{
  uint64_t value1;

  value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x10) + 0x580);
  *(uint64_t *)(*(int64_t *)(argument1 + 0x10) + 0x580) = argument2;
  return value1;
}
}   // namespace ns_hkbInternal_hksi_lua_atpanic

// @f4 0x141a03690
namespace ns_hkbInternal_hksi_lua_call {
void hkbInternal_hks_vm_call_internal(void* obj, int64_t index, int value, int flags);

void hkbInternal_hksi_lua_call(void* obj, int index, int value)
{
	hkbInternal_hks_vm_call_internal(obj, index, value, 0);
}
}   // namespace ns_hkbInternal_hksi_lua_call

// @f4 0x141a036b0
namespace ns_hkbInternal_hksi_lua_close {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The script VM tick is stubbed out.
// src: PC_PDB_2019 0x141a036b0
void hksi_lua_close(lua_State* s)
{
}

}
}   // namespace ns_hkbInternal_hksi_lua_close

// @f4 0x141a036c0
namespace ns_hkbInternal_hksi_lua_concat {
// Havok Script (hks) API: lua_concat, as Lua 5.1's lapi.c (luaV_concat's loop inlined, hks style).
namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    namespace hks
    {
        class InternString;

        enum Metamethod
        {
            HKS_TM_CONCAT = 9
        };

        class StringTable
        {
        public:
            InternString* internHashed(lua_State* L, const char* str, size_t len, unsigned int hash);
        };

        class CallStack
        {
        public:
            void growApiStack(lua_State* L, int extra);
        };

        void callBinaryHandler(lua_State* L, const HksObject* p1, const HksObject* p2, Metamethod event,
                               const char* opName, const hksInstruction* pc);
    }

    struct HksGlobal
    {
        uint8_t pad0000[0x1a8];
        hks::StringTable m_stringTable;   // 0x1a8
    };

    struct lua_State
    {
        uint8_t pad0000[0x10];
        HksGlobal* m_global;          // 0x10
        hks::CallStack m_callStack;   // 0x18
        uint8_t pad0019[0x2f];
        HksObject* m_top;             // 0x48
        HksObject* m_base;            // 0x50
        HksObject* m_stackEnd;        // 0x58
    };

    enum
    {
        LUA_TNUMBER = 3,
        LUA_TSTRING = 4
    };

    int concatenateStrings(lua_State* L, int total);

    extern const char string_2[];   // ""
    extern const char string_699[];   // the concatenation operator's name

    __forceinline bool hks_obj_tostringable(const HksObject* o)
    {
        unsigned int t = o->t & 0xf;
        return t == LUA_TNUMBER || t == LUA_TSTRING;
    }

    // src: PC_PDB_2019 0x141a036c0
    void hksi_lua_concat(lua_State* L, int n)
    {
        if (n < 0)
            return;
        if (n == 0)
        {
            // push the empty string
            hks::InternString* s = L->m_global->m_stringTable.internHashed(L, string_2, 0, 0x6b6f7265);
            L->m_top->v = s;
            L->m_top->t = LUA_TSTRING;
            ++L->m_top;
            return;
        }
        if (n == 1)
            return;
        do
        {
            if (L->m_top + 3 > L->m_stackEnd)
                L->m_callStack.growApiStack(L, 3);
            HksObject* __restrict top = L->m_top;
            const HksObject* o1 = top - 2;
            const HksObject* o2 = top - 1;
            uint32_t t2 = o2->t & 0xf;
            if (hks_obj_tostringable(o1) && (t2 == LUA_TSTRING || t2 == LUA_TNUMBER))
                n -= concatenateStrings(L, n) - 1;
            else
            {
                hks::callBinaryHandler(L, o1, o2, hks::HKS_TM_CONCAT, string_699, 0);
                // the result is pushed above the operands: move it below them and drop them
                top = L->m_top;
                HksObject c = *(top + (-1));
                top[-1] = top[-2];
                top[-2] = top[-3];
                top[-3] = c;
                --n;
                L->m_top -= 2;
            }
        } while (n > 1);
    }
}
}   // namespace ns_hkbInternal_hksi_lua_concat

// @f4 0x141a03820
namespace ns_hkbInternal_hksi_lua_cpcall {
struct StampEntry {
    uint32_t kind;
    void* object;
};

struct OwnerData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    StampEntry* entry;
};

void hkbInternal_hksi_hks_pushcclosure(void* self, void* arg, void* unused, uint32_t zero, uint32_t zeroStack, uint32_t zeroStack2);
void hkbInternal_hksi_lua_pcall(void* self, uint32_t count, void* unused, uint32_t zero);

void hkbInternal_hksi_lua_cpcall(OwnerData* owner, void* arg, void* object)
{
    hkbInternal_hksi_hks_pushcclosure(owner, arg, 0, 0, 0, 0);

    StampEntry* entry = owner->entry;
    entry->object = object;
    entry->kind = 2;
    owner->entry = entry + 1;

    hkbInternal_hksi_lua_pcall(owner, 1, 0, 0);
}
}   // namespace ns_hkbInternal_hksi_lua_cpcall

// @f4 0x141a03880
namespace ns_hkbInternal_hksi_lua_createtable {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct HashTable {
    static HashTable* Create(lua_State* s, unsigned int narr, unsigned int nrec);
};

} // namespace hks

enum HksObjectType {
    TTABLE = 5
};

union HksValue {
    hks::HashTable* table;
    void* ptr;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State {
    void* m_chunkHeaderNext;
    void* m_chunkHeaderSize;
    void* m_global;
    void* m_callStackRecords;
    void* m_callStackLastRecord;
    void* m_callStackCurrent;
    void* m_callStackCurrentLuaPc;
    void* m_callStackHookReturnAddr;
    void* m_callStackHookLevel;
    hks::ApiStack m_apistack;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);

// src: PC_PDB_2019 0x141a03880
void hksi_lua_createtable(lua_State* s, int narr, int nrec) {
    HksObject tableObj;
    tableObj.v.table = hks::HashTable::Create(s, narr, nrec);
    tableObj.t = TTABLE;
    HksObject* top = s->m_apistack.top;
    *top = tableObj;
    s->m_apistack.top = top + 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_createtable

// @f4 0x141a038c0
namespace ns_hkbInternal_hksi_lua_dump {
void hkbInternal_hksi_hks_dump(void*, void*, void*, int);

void hkbInternal_hksi_lua_dump(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hksi_hks_dump(apArg1, apArg2, apArg3, 0);
}
}   // namespace ns_hkbInternal_hksi_lua_dump

// @f4 0x141a038d0
namespace ns_hkbInternal_hksi_lua_error {
void hkbInternal_hksi_hks_error(void*, unsigned int);

void hkbInternal_hksi_lua_error(void* apArg1)
{
    hkbInternal_hksi_hks_error(apArg1, 0xffffff9c);
}
}   // namespace ns_hkbInternal_hksi_lua_error

// @f4 0x141a038e0
namespace ns_hkbInternal_hksi_lua_gc {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_gc@hkbInternal@@YAHPEAUlua_State@1@HH@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal { struct lua_State; int hksi_lua_gc(lua_State* s, int what, int data); }
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_CClosure;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Closure;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Header;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_State;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_StructInst;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Table;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Userdata;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	enum HksObjectType {};
}
namespace hkbInternal { namespace hks {
	enum GCResumePhase {};
}}
namespace hkbInternal { namespace hks {
	enum GC_Call_Type {};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
	friend int hkbInternal::hksi_lua_gc(hkbInternal::lua_State* s, int what, int data);
		private:
		void createFinalizerState();
	public:
		int setStepMul(int mul);
		int stepNonIncremental(hkbInternal::lua_State * callingState, hkbInternal::hks::GC_Call_Type callType);
		int stepIncremental(hkbInternal::lua_State * callingState, hkbInternal::hks::GC_Call_Type callType, int size);
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal {
	int hksi_lua_gc(hkbInternal::lua_State * s, int what, int data);
}
// ref: Lua 5.1.5 lapi.c lua_gc (MIT), the base of Havok Script
namespace hkbInternal {
int hksi_lua_gc(lua_State* s, int what, int data)
{
    int res = 0;
    switch (what)
    {
    case 0:
        s->m_global->m_collector.m_stopped = true;
        break;
    case 1:
    {
        hks::GarbageCollector& gc = s->m_global->m_collector;
        gc.m_stopped = false;
        if (gc.m_finalizerState == 0)
            gc.createFinalizerState();
        break;
    }
    case 3:
        res = (int)s->m_global->m_memory.m_used / 1024;
        break;
    case 4:
        res = (int)s->m_global->m_memory.m_used % 1024;
        break;
    case 6:
        res = s->m_global->m_collector.m_pauseMultiplier;
        s->m_global->m_collector.m_pauseMultiplier = data;
        break;
    case 7:
        res = s->m_global->m_collector.setStepMul(data);
        break;
    case 2:
        s->m_global->m_collector.stepNonIncremental(s, (hks::GC_Call_Type)1);
        break;
    case 5:
        res = s->m_global->m_collector.stepIncremental(s, (hks::GC_Call_Type)1, data);
        break;
    default:
        res = -1;
        break;
    }
    return res;
}
}
}   // namespace ns_hkbInternal_hksi_lua_gc

// @f4 0x141a03a30
namespace ns_hkbInternal_hksi_lua_getallocf {
uint64_t hkbInternal_hksi_lua_getallocf(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = *(uint64_t **)(argument1 + 0x10);
  if (argument2 != (uint64_t *)0x0) {
    *argument2 = value1[1];
  }
  return *value1;
}
}   // namespace ns_hkbInternal_hksi_lua_getallocf

// @f4 0x141a03a50
namespace ns_hkbInternal_hksi_lua_load {
extern void hkbInternal_hksi_hks_load(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hksi_lua_load(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkbInternal_hksi_hks_load((uint64_t)(argument1), (uint64_t)(*(int64_t *)(argument1 + 0x10) + 0x558), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace ns_hkbInternal_hksi_lua_load

// @f4 0x141a03a80
namespace ns_hkbInternal_hksi_lua_newthread {
extern "C" {
extern char hkbInternal_hks_StaticStringCache_s_strings_35_m_flags[];
}

// hkbInternal_hksi_lua_newthread: 245 bytes.
// Real name (PC_PDB_2019): hkbInternal::hksi_lua_newthread
// Declaration: hkbInternal::lua_State* hkbInternal::hksi_lua_newthread(hkbInternal::lua_State* s)
// Decorated: ?hksi_lua_newthread@hkbInternal@@YAPEAUlua_State@1@PEAU21@@Z
// Locals: thread
// Original source file: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp
// Tag it: // src: PC_PDB_2019 0x141a03a80   (pack.json "pdb" has the layouts of the classes involved)
// src: PC_PDB_2019 0x141a03a80

namespace hkbInternal {
struct lua_State;
namespace hks {
    enum AllocTypes { ALLOC_TYPE_THREAD = 0xe };
    typedef struct { int type; void* value; } HksObject;
    typedef struct { HksObject* top; HksObject* base; } ApiStack;
    struct HksState {
        char m_pad00[0xb0];
        lua_State* m_state;
    };
    struct HksGlobal {
        char m_pad00[0x200];
        HksState* m_state;
    };
    struct DebugHook {
        void* m_hook;
        unsigned int m_flags;
        char m_padD4[4];
        unsigned int m_value;
        char m_padDC[0xc];
    };
    void* getMemoryNoSweep(lua_State*, size_t, AllocTypes);
}

struct lua_State {
    char m_pad00[0x10];
    hks::HksGlobal* m_global;
    char m_pad18[0x30];
    hks::ApiStack m_apistack;
    char m_pad58[0x18];
    hks::HksObject globals;
    hks::HksObject m_cEnv;
    char m_pad90[0x18];
    const char* m_name;
    lua_State* m_next;
    lua_State* m_nextStateStack;
    unsigned int m_status;
    unsigned int m_error;
    hks::DebugHook m_debugHook;
};

extern "C" {
void hkbInternal_init_state_common(hkbInternal::lua_State*, hkbInternal::lua_State*);
}

lua_State* hksi_lua_newthread(lua_State* s) {
    lua_State* thread = (lua_State*)hks::getMemoryNoSweep(
        s, sizeof(lua_State), hks::ALLOC_TYPE_THREAD);
    memset((char*)thread + 0x10, 0, 0xd8);
    thread->m_name = hkbInternal_hks_StaticStringCache_s_strings_35_m_flags;
    memcpy(&thread->globals, &s->globals, sizeof(hks::HksObject));
    thread->m_global = s->m_global;
    thread->m_debugHook.m_hook = s->m_debugHook.m_hook;
    thread->m_debugHook.m_flags = s->m_debugHook.m_flags;
    thread->m_debugHook.m_value = s->m_debugHook.m_value;
    thread->m_status = 1;

    thread->m_next = s->m_global->m_state->m_state;
    s->m_global->m_state->m_state = thread;

    hks::HksObject top = { 8, thread };
    hks::HksObject* topPtr = s->m_apistack.top;
    *topPtr = top;
    s->m_apistack.top = topPtr + 1;
    hkbInternal_init_state_common(s, thread);
    return thread;
}
}
}   // namespace ns_hkbInternal_hksi_lua_newthread

// @f4 0x141a03b80
namespace ns_hkbInternal_hksi_lua_newuserdata {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        enum
        {
            TUSERDATA = 7,
            TCFUNCTION = 10
        };

        class CallStack
        {
        public:
            void* m_records;
            void* m_lastrecord;
            void* m_current;
            const void* m_current_lua_pc;
            const void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        struct UserData
        {
            static UserData* Create(lua_State* s, size_t size);

            size_t m_hash;
            UserData* m_next;
            void* m_meta;
            size_t m_size;
        };

        struct cclosure
        {
            static cclosure* Create(lua_State* s, int (*function)(lua_State*), int numUpvalues, int isHksFunc, int treatClosureAsFunc);
        };

        struct HksGlobal
        {
            void* unk000;
            void* unk008;
            void* unk010;
            void* unk018;
            void* unk020;
            void* unk028;
            void* unk030;
            void* unk038;
            void* unk040;
            void* unk048;
            void* unk050;
            void* unk058;
            void* unk060;
            void* unk068;
            void* unk070;
            void* unk078;
            void* unk080;
            void* unk088;
            void* unk090;
            void* unk098;
            void* unk0a0;
            void* unk0a8;
            void* unk0b0;
            void* unk0b8;
            void* unk0c0;
            void* unk0c8;
            void* unk0d0;
            void* unk0d8;
            void* unk0e0;
            void* unk0e8;
            void* unk0f0;
            void* unk0f8;
            void* unk100;
            void* unk108;
            void* unk110;
            void* unk118;
            void* unk120;
            void* unk128;
            void* unk130;
            void* unk138;
            void* unk140;
            void* unk148;
            void* unk150;
            void* unk158;
            void* unk160;
            void* unk168;
            void* unk170;
            void* unk178;
            void* unk180;
            void* unk188;
            void* unk190;

            UserData* m_userDataList;
        };
    }

    struct lua_State
    {
        void* m_next;
        void* m_flags;
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    void hksi_hks_setfname(lua_State* s, const char* name);

    // Creates a full userdata of `size` bytes, pushes it and returns its memory.
    // src: PC_PDB_2019 0x141a03b80
    void* hksi_lua_newuserdata(lua_State* s, size_t size)
    {
        hks::UserData* ud = hks::UserData::Create(s, size);
        HksObject o;
        o.t = hks::TUSERDATA;
        o.v.ptr = ud;
        hks_pushobject(s, o);
        hks::HksGlobal* g = s->m_global;
        ud->m_hash &= ~size_t(1);
        if (g->m_userDataList->m_next == ud)
        {
            g->m_userDataList = ud;
        }
        return ud + 1;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_newuserdata

// @f4 0x141a03be0
namespace ns_hkbInternal_hksi_lua_pcall {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
} // namespace hks
union HksValue {
  hks::cclosure *cClosure;
  hks::HksClosure *closure;
  hks::UserData *userData;
  hks::HashTable *table;
  hks::StructInst *tstruct;
  hks::InternString *str;
  lua_State *thread;
  void *ptr;
  float number;
  unsigned native;
  int boolean;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
namespace hks {
struct CallStack {
  struct ActivationRecord {
    HksObject *m_base;
    const hksInstruction *m_returnAddress;
    short m_tailCallDepth, m_numVarargs;
    int m_numExpectedReturns;
  };
  ActivationRecord *m_records, *m_lastrecord, *m_current;
  const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
  int m_hook_level;
  void recoverFromError(lua_State *, int, HksObject *);
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
} // namespace hks
namespace hks {
struct HksGlobal;
struct UpValue;
struct CallSite;
struct InternString;
struct DebugHook {
  void (*m_callback)();
  int m_mask, m_count, m_counter;
  bool m_inuse;
  const hksInstruction *m_prevPC;
};
} // namespace hks
struct lua_State {
  char gcObject[16];
  hks::HksGlobal *m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
  hks::UpValue *pending;
  HksObject globals, m_cEnv;
  hks::CallSite *m_callsites;
  int m_numberOfCCalls;
  void *m_context;
  hks::InternString *m_name;
  lua_State *m_next, *m_nextStateStack;
  int m_status, m_error;
  hks::DebugHook m_debugHook;
};
namespace hks {
typedef void (*ProtectedFunction)(lua_State *, void *, int,
                                  const hksInstruction *);
int runProtected(lua_State *, ProtectedFunction, void *, int);
void vm_call_internal(lua_State *, void *, int, const hksInstruction *);
} // namespace hks

// src: PC_PDB_2019 0x141a03be0
int hksi_lua_pcall(lua_State *s, int nargs, int nresults, int errfunc) {
  hks::ApiStack &stack = s->m_apistack;
  hks::CallStack &calls = s->m_callStack;
  int base = int(stack.base - stack.bottom);
  int top = int(stack.top - stack.bottom);
  int level = int(calls.m_current - calls.m_records);
  int depth = s->m_numberOfCCalls;
  bool inHook = s->m_debugHook.m_inuse;
  void *arg = reinterpret_cast<void *>(static_cast<ptrdiff_t>(nargs));
  int status = hks::runProtected(s, hks::vm_call_internal, arg, nresults);
  if (!status)
    return 0;
  {
    if (errfunc) {
      int index = (errfunc < 0 ? top : base - 1) + errfunc;
      HksObject *handler = stack.bottom + index;
      unsigned type = handler->t & 15;
      int handlerStatus = 1;
      if (type - 9u <= 1u) {
        HksObject *end = stack.top + 1;
        *stack.top = *handler;
        stack.top = end;
        HksObject *function = end - 1, *argument = end - 2;
        HksObject callback = *function;
        *function = *argument;
        *argument = callback;
        stack.top = end;
        handlerStatus = hks::runProtected(s, hks::vm_call_internal,
                                          reinterpret_cast<void *>(1), 1);
      }
      if (handlerStatus) {
        status = -300;
      }
    }
    s->m_numberOfCCalls = depth;
    calls.recoverFromError(s, level,
                           s->m_apistack.bottom + (ptrdiff_t(top) - nargs));
    HksObject *error = stack.top - 1;
    stack.base = stack.bottom + base;
    stack.top = stack.bottom + (ptrdiff_t(top) - (nargs + 1));
    HksObject *slot = stack.top;
    *slot = *error;
    s->m_apistack.top = slot + 1;
    if (s->m_debugHook.m_inuse && !inHook) {
      calls.m_hook_return_addr = 0;
      calls.m_hook_level = -2;
      s->m_debugHook.m_inuse = inHook;
    }
  }
  return status;
}
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_pcall

// @f4 0x141a03dc0
namespace ns_hkbInternal_hksi_lua_pushfstring {
// src: PC_PDB_2019 0x141a03dc0

namespace hkbInternal
{
    struct lua_State
    {
    };

    // The formatter that takes a prepared argument list.
    const char* hksi_lua_pushvfstring(lua_State* L, const char* pfmt, char* args);

    // src: PC_PDB_2019 0x141a03dc0
    char const* hksi_lua_pushfstring(lua_State* L, char const* pfmt, ...)
    {
        va_list args;
        va_start(args, pfmt);
        const char* result = hksi_lua_pushvfstring(L, pfmt, args);
        va_end(args);
        return result;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_pushfstring

// @f4 0x141a03df0
namespace ns_hkbInternal_hksi_lua_pushvfstring {
namespace hkbInternal {

struct HksObj {
    uint32_t t;
    void* v;
};

struct HksGlobal {
    uint8_t pad00[0x1a8];
    uint8_t stringTable[1];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    HksObj* top;
};

extern "C" {
int __fastcall hkbInternal_hkss_stringPrintVector(char* buf, int size, const char* fmt, void* args);
char* __fastcall hkbInternal_hks_StringTable_internHashed(void* st, lua_State* s, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Formats a string into a stack buffer, interns it, pushes it on the Lua stack, and returns its C string.
// src: PC_PDB_2019 0x141a03df0
const char* hksi_lua_pushvfstring(lua_State* s, const char* fmt, void* args) {
    char buf[512];
    int n = hkbInternal_hkss_stringPrintVector(buf, 512, fmt, args);
    size_t len = static_cast<size_t>(n);
    HksGlobal* g = s->m_global;
    char* istr = hkbInternal_hks_StringTable_internHashed(g->stringTable, s, buf, len, stringHash_inline(buf, len));
    HksObj obj;
    obj.t = 4;
    obj.v = istr;
    HksObj* top = s->top;
    *top = obj;
    s->top = top + 1;
    return istr + 0x14;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_pushvfstring

// @f4 0x141a040b0
namespace ns_hkbInternal_hksi_lua_resume {
// Resumes a suspended coroutine and reports how it stopped.

namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;

    namespace hks
    {

        // src: reasoned name
        struct GlobalState
        {
            uint64_t unk000;
            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
            uint64_t unk1F8;
            lua_State* mainThread;
        };

        void vm_resume(lua_State* s, void* userData, int argCount, const hksInstruction* instruction);
        int runProtected(lua_State* s, void (*func)(lua_State*, void*, int, const hksInstruction*), void* userData, int argCount);
    }

    struct lua_State
    {
        uint64_t unk000;
        uint64_t unk008;
        hks::GlobalState* global;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t unk038;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t unk058;
        uint64_t unk060;
        uint64_t unk068;
        uint64_t unk070;
        uint64_t unk078;
        uint64_t unk080;
        uint64_t unk088;
        uint64_t unk090;
        uint64_t unk098;
        uint64_t unk0A0;
        uint64_t unk0A8;
        uint64_t unk0B0;
        uint64_t unk0B8;
        int status;
        int errorCode;
    };

    int hksi_luaL_error(lua_State* s, const char* format, ...);
    void hksi_lua_pushlstring(lua_State* s, const char* text, size_t length);

    // src: PC_PDB_2019 0x141a040b0
    int hksi_lua_resume(lua_State* s, int argCount)
    {
        if (s->global->mainThread == s)
            return hksi_luaL_error(s, "You cannot resume the main state");

        if (s->status != 1 && s->status != 3)
        {
            hksi_lua_pushlstring(s, "cannot resume non-suspended coroutine", sizeof("cannot resume non-suspended coroutine") - 1);
            return -100;
        }

        if (hks::runProtected(s, hks::vm_resume, reinterpret_cast<void*>(static_cast<intptr_t>(argCount)), 0) != 0)
        {
            s->status = 4;
            s->errorCode = -100;
        }

        switch (s->status)
        {
        case 1:
        case 2:
            return 0;
        case 3:
            return -2;
        case 4:
            return s->errorCode;
        }
        return 0;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_resume

// @f4 0x141a04170
namespace ns_hkbInternal_hksi_lua_setallocf {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* hkbInternal_hksi_lua_setallocf(Object* apArg1, void* apArg2, void* apArg3)
{
    Object2* value = apArg1->m10;
    apArg1->m10->m0 = apArg2;
    value->m8 = apArg3;
    return value;
}
}   // namespace ns_hkbInternal_hksi_lua_setallocf

// @f4 0x141a04190
namespace ns_hkbInternal_hksi_lua_typename {
// src: PC_PDB_2019 0x141a04190

namespace hkbInternal
{
struct lua_State;

extern char const* hkbInternal_hks_TypeName_1[];

char const* hksi_lua_typename(lua_State* s, int tp)
{
    return hkbInternal_hks_TypeName_1[tp];
}
}
}   // namespace ns_hkbInternal_hksi_lua_typename

// @f4 0x141a041b0
namespace ns_hkbInternal_hksi_lua_yield {
namespace hkbInternal
{
    struct HksObject
    {
        uint64_t value;
        uint64_t type;
    };

    struct lua_State;

    struct HksGlobal
    {
        char pad00[0x200];
        lua_State* m_mainState;                 // 0x200
    };

    struct ApiStack
    {
        HksObject* m_top;                       // 0x48 in lua_State
        HksObject* m_base;                      // 0x50
        HksObject* m_alloc;
        HksObject* m_bottom;
    };

    struct lua_State
    {
        char pad00[0x10];
        HksGlobal* m_global;                    // 0x10
        char pad18[0x30];
        ApiStack m_apistack;                    // 0x48
        char pad68[0x30];
        int m_numberOfCCalls;                   // 0x98
        char pad9c[0x24];
        int m_status;                           // 0xc0
    };

    int hksi_luaL_error(lua_State* s, const char* fmt, ...);
    int hksi_lua_yield(lua_State* s, int nresults);
}

extern const char string_1861[];

// src: PC_PDB_2019 0x141a041b0
int hkbInternal::hksi_lua_yield(hkbInternal::lua_State* s, int nresults)
{
    using namespace hkbInternal;
    if (s->m_status != 2)
    {
        if (s->m_status == 3)
            return hksi_luaL_error(s, "attempt to yield a yielded coroutine");
        return hksi_luaL_error(s, "attempt to yield a paused coroutine");
    }
    if (s->m_numberOfCCalls > 1)
        return hksi_luaL_error(s, string_1861);
    if (s->m_global->m_mainState == s)
        return hksi_luaL_error(s, "You cannot yield the main state");
    for (int i = 0; i < nresults; i++)
        s->m_apistack.m_base[i] = s->m_apistack.m_top[i - nresults];
    s->m_apistack.m_top = s->m_apistack.m_base + nresults;
    s->m_status = 3;
    return -0x39355;
}
}   // namespace ns_hkbInternal_hksi_lua_yield

// @f4 0x141a042a0
namespace ns_hkbInternal_hksi_hks_pushnamedcclosure {
// src: PC_PDB_2019 0x141a042a0
//
// hksi_hks_pushnamedcclosure: pushes a C closure and gives it a name, with the
// profiler flag forwarded and no extra closure values.

namespace hkbInternal
{
struct lua_State;

void hksi_hks_pushcclosure(lua_State* s, int (*pfn)(lua_State*), int n, const char* functionName, int uiFlags,
                           int bTreatClosureAsFuncForProf);

void hksi_hks_pushnamedcclosure(lua_State* s, int (*pfn)(lua_State*), int n, const char* functionName,
                                int bTreatClosureAsFuncForProf)
{
	hksi_hks_pushcclosure(s, pfn, n, functionName, 0, bTreatClosureAsFuncForProf);
}
}
}   // namespace ns_hkbInternal_hksi_hks_pushnamedcclosure

// @f4 0x141a042e0
namespace ns_hkbInternal_hksi_hks_dump {
namespace hkbInternal {
namespace hks {
class BytecodeWriter;
}
}

hkbInternal::hks::BytecodeWriter* hkbInternal_hks_BytecodeWriter_getGcPrev(hkbInternal::hks::BytecodeWriter* writer);

namespace hkbInternal {

enum HksBytecodeStrippingLevel {
    HKS_STRIP_NONE = 0,
    HKS_STRIP_DEBUG = 1,
    HKS_STRIP_ALL = 2
};

enum HksObjectType {
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12
};

struct lua_State;

typedef int (*HksWriter)(lua_State*, const void*, unsigned __int64, void*);

namespace hks {

struct Method;
class BytecodeWriter;

class BytecodeWriter {
public:
    BytecodeWriter(lua_State* s, HksWriter writer, void* data, HksBytecodeStrippingLevel strippingLevel, BytecodeWriter* prev);
    int dumpFunction(const Method* method);

    lua_State* m_state;
    HksWriter m_writer;
    void* m_data;
    HksBytecodeStrippingLevel m_strippingLevel;
    int m_endianness;
    int m_status;
    int m_pad24;
    void* m_prototypes;
    int m_prototypeCount;
    int m_pad34;
    BytecodeWriter* m_gcPrev;
    unsigned __int64 m_bytesWritten;
    unsigned __int64 unk48;
};

struct HksGlobal {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unkA0;
    unsigned __int64 unkA8;
    unsigned __int64 unkB0;
    unsigned __int64 unkB8;
    unsigned __int64 unkC0;
    unsigned __int64 unkC8;
    unsigned __int64 unkD0;
    unsigned __int64 unkD8;
    unsigned __int64 unkE0;
    unsigned __int64 unkE8;
    unsigned __int64 unkF0;
    unsigned __int64 unkF8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    BytecodeWriter* m_bytecodeWriter;
};

struct cclosure {
    unsigned __int64 m_flags;
    void* m_next;
    Method* m_method;
};

} // namespace hks

struct HksObject {
    unsigned int t;
    unsigned int m_pad04;
    hks::cclosure* cClosure;
};

namespace hks {

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State {
    unsigned __int64 m_flags;
    void* m_nextChunk;
    hks::HksGlobal* m_global;
    unsigned __int64 m_callStack00;
    unsigned __int64 m_callStack08;
    unsigned __int64 m_callStack10;
    unsigned __int64 m_callStack18;
    unsigned __int64 m_callStack20;
    unsigned __int64 m_callStack28;
    hks::ApiStack m_apistack;
};

static __inline bool hksi_lua_isfunction_stack(lua_State* s, int index)
{
    const HksObject* o = s->m_apistack.top + index;
    return o >= s->m_apistack.base && ((o->t & 0xf) == TIFUNCTION || (o->t & 0xf) == TCFUNCTION);
}

static __inline bool hksi_lua_iscfunction_stack(lua_State* s, int index)
{
    const HksObject* o = s->m_apistack.top + index;
    return o >= s->m_apistack.base && (o->t & 0xf) == TCFUNCTION;
}

// src: PC_PDB_2019 0x141a042e0
int hksi_hks_dump(lua_State* s, int (*writer)(lua_State*, const void*, unsigned __int64, void*), void* data, HksBytecodeStrippingLevel strippingLevel)
{
    // Q14: initializing result = 1 before the branch keeps m_apistack.top in rax
    // across the function checks and reproduces the original register allocation.
    int result = 1;
    if (hksi_lua_isfunction_stack(s, -1) && !hksi_lua_iscfunction_stack(s, -1))
    {
        const hks::Method* method = s->m_apistack.top[-1].cClosure->m_method;
        hks::BytecodeWriter serializer(s, writer, data, strippingLevel, s->m_global->m_bytecodeWriter);
        s->m_global->m_bytecodeWriter = &serializer;
        result = serializer.dumpFunction(method);
        s->m_global->m_bytecodeWriter = hkbInternal_hks_BytecodeWriter_getGcPrev(&serializer);
    }
    return result;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_dump

// @f4 0x141a043c0
namespace ns_hkbInternal_hksi_hks_dumpstats {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_hks_dumpstats@hkbInternal@@YAXPEAUlua_State@1@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		unsigned int contiguousArraySize() const;
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal {
	void hksi_hks_dumpstats(hkbInternal::lua_State * s);
}
namespace hkbInternal {
	char const * hksi_hks_getname(hkbInternal::lua_State * s);
}
// ref: Lua 5.1.5 (MIT), the base of Havok Script
namespace hkbInternal {
extern char string_1856[];
extern char string_1857[];
extern char string_1858[];
extern char string_1859[];
extern char string_1860[];
extern char string_35[];
typedef void (*hksLogFn)(lua_State*, const char*, ...);
void hksi_hks_dumpstats(lua_State* s)
{
    hks::HksGlobal* g = s->m_global;
    hksLogFn log = (hksLogFn)g->m_logFunction;
    unsigned arraySize = g->m_registry.v.table->contiguousArraySize();
    unsigned globalSize = s->globals.v.table->m_mask + 1;
    unsigned stringSize = g->m_stringTable.m_mask + 1;
    unsigned scount = g->m_stringTable.m_count;
    unsigned __int64 hw = g->m_memory.m_highwatermark;
    log(s, string_1856, hksi_hks_getname(g->m_root));
    log(s, string_1857, arraySize);
    log(s, string_1858, globalSize);
    log(s, string_1859, stringSize, scount);
    log(s, string_1860, hw >> 10);
    log(s, string_35);
}
}
}   // namespace ns_hkbInternal_hksi_hks_dumpstats

// @f4 0x141a044c0
namespace ns_hkbInternal_hksi_hks_load {
int hkbInternal_hks_Compiler(void* pState, const void* pOptions, void* pReader, void* pReaderData, const char* pChunkName);

int hkbInternal_hksi_hks_load(void* pState, const void* pOptions, void* pReader, void* pReaderData, const char* pChunkName)
{
    return hkbInternal_hks_Compiler(pState, pOptions, pReader, pReaderData, pChunkName ? pChunkName : "?");
}
}   // namespace ns_hkbInternal_hksi_hks_load

// @f4 0x141a044f0
namespace ns_hkbInternal_hksi_hks_newstate {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
class HksStateSettings;
struct lua_State;
namespace hks {
enum AllocTypes {};
struct HashTable;
class MemoryManager;
class StaticStringCache;
class StringTable;
}
}
namespace hkbInternal { int hksi_lua_gc(hkbInternal::lua_State *, int, int); }
namespace hkbInternal { void hksi_hks_setname(hkbInternal::lua_State *, char const *); }
namespace hkbInternal { namespace hks { void * getMemoryNoHeader(hkbInternal::lua_State *, unsigned __int64, hkbInternal::hks::AllocTypes); }}
namespace hkbInternal { hkbInternal::lua_State * hksi_hks_newstate(hkbInternal::HksStateSettings const & settings); }
namespace hkbInternal {
namespace hks {
struct HashTable {
public:
    static hkbInternal::hks::HashTable * Create(hkbInternal::lua_State *, unsigned int, unsigned int);
};
class MemoryManager {
public:
    hkbInternal::lua_State * allocateMainState();
};
class StaticStringCache {
public:
    void initialize(hkbInternal::lua_State *);
};
class StringTable {
public:
    void init(hkbInternal::lua_State *, unsigned int);
};
}
}

extern uint8_t hkbInternal_gcDisabledPolicy;

void hkbInternal_hks_MemoryManager_init(uint8_t *, vfunc_t *, uint8_t *);

void hkbInternal_hks_GarbageCollector_initialize(uint8_t *, uint8_t *, int, int, vfunc_t *, int);

uint8_t hkbInternal_init_state_common(uint8_t *, uint8_t *);

struct Callbacks40 {
    uint64_t entries[5];
};

// src: PC_PDB_2019 0x141a044f0
hkbInternal::lua_State * hkbInternal::hksi_hks_newstate(hkbInternal::HksStateSettings const & settings)
{
    uint8_t * a1 = (uint8_t *)&settings;
    uint8_t *self;
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *v3;

    self = (uint8_t *)(*(uint64_t (**)(uint64_t, uint64_t, uint64_t, uint64_t))(a1 + 8))(*(uint64_t *)(a1 + 0x10),0,0,0x5a8);
    memset(self,0,0x5a8);
    *(uint32_t *)(self + 0x590) = *(uint32_t *)(a1 + 0x70);
    *(uint64_t *)(self + 0x598) = *(uint64_t *)(a1 + 0x20);
    *(uint64_t *)(self + 0x580) = *(uint64_t *)(a1 + 0x18);
    *(Callbacks40 *)(self + 0x558) = *(Callbacks40 *)(a1 + 0x40);
    *(uint32_t *)(self + 0x1c0) = *(uint32_t *)(a1 + 0x80);
    *(uint32_t *)(self + 0x5a0) = *(uint32_t *)(a1 + 0x84);
    hkbInternal_hks_MemoryManager_init(self,*(vfunc_t **)(a1 + 8), *(uint8_t **)(a1 + 0x10));
    v1 = ((uint8_t *)(((hkbInternal::hks::MemoryManager *)(self))->allocateMainState()));
    memset(v1 + 0x10,0,0xd8);
    *(uint8_t **)(self + 0x200) = v1;
    *(uint8_t **)(v1 + 0x10) = self;
    *(uint32_t *)(v1 + 0xc0) = 2;
    *(uint32_t *)(self + 0x1c4) = 1;
    hkbInternal_hks_GarbageCollector_initialize((uint8_t *)(self + 0x58),v1,*(int *)a1,*(int *)(a1 + 4), (vfunc_t *)&hkbInternal_gcDisabledPolicy,*(int *)(a1 + 0x88));
    hkbInternal_init_state_common(v1,v1);
    ((hkbInternal::hks::StringTable *)((uint8_t *)(self + 0x1a8)))->init((hkbInternal::lua_State *)(v1), *(uint32_t *)(a1 + 0x38));
    v2 = ((uint8_t *)(hkbInternal::hks::HashTable::Create((hkbInternal::lua_State *)(v1), 0, *(uint32_t *)(a1 + 0x30))));
    *(uint8_t **)(*(int64_t *)(v1 + 0x10) + 0x1d0) = v2;
    *(uint32_t *)(*(int64_t *)(v1 + 0x10) + 0x1c8) = 5;
    v2 = ((uint8_t *)(hkbInternal::hks::HashTable::Create((hkbInternal::lua_State *)(v1), 0, 0x10)));
    *(uint8_t **)(*(int64_t *)(v1 + 0x10) + 0x1e8) = v2;
    v3 = ((uint8_t *)(hkbInternal::hks::getMemoryNoHeader((hkbInternal::lua_State *)(v1), 0x80, (hkbInternal::hks::AllocTypes)(0x13))));
    *(uint8_t **)(*(int64_t *)(v1 + 0x10) + 0x1d8) = v3;
    *(uint16_t *)(*(int64_t *)(v1 + 0x10) + 0x1e0) = 0;
    *(uint16_t *)(*(int64_t *)(v1 + 0x10) + 0x1e2) = 0x10;
    v2 = ((uint8_t *)(hkbInternal::hks::HashTable::Create((hkbInternal::lua_State *)(v1), 0, *(uint32_t *)(a1 + 0x34))));
    *(uint8_t **)(v1 + 0x78) = v2;
    *(uint32_t *)(v1 + 0x70) = 5;
    ((hkbInternal::hks::StaticStringCache *)((uint8_t *)(self + 0x208)))->initialize((hkbInternal::lua_State *)(v1));
    hkbInternal::hksi_hks_setname((hkbInternal::lua_State *)(v1), (char const *)(*(char **)(a1 + 0x28)));
    *(uint64_t *)(*(int64_t *)(v1 + 0x10) + 0x178) = *(uint64_t *)(a1 + 0x78);
    hkbInternal::hksi_lua_gc((hkbInternal::lua_State *)(v1), 1, 1);
    return (hkbInternal::lua_State *)(v1);
}
}   // namespace ns_hkbInternal_hksi_hks_newstate

// @f4 0x141a04730
namespace ns_hkbInternal_hksi_hks_setname {
namespace hkbInternal {

struct HksObj {
    uint32_t t;
    void* v;
};

struct HksGC {
    uint8_t pad00[0x60];
    uint32_t mode;
};

struct HksGlobal {
    uint8_t pad00[0x58];
    HksGC gc;
    uint8_t padbc[0xec];
    uint8_t stringTable[1];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x90];
    void* name;
};

extern "C" {
void* __fastcall hkbInternal_hks_StringTable_internHashed(void* st, lua_State* s, const char* str, size_t len, uint32_t hash);
void __fastcall hkbInternal_hks_GarbageCollector_writeBarrier(HksGC* gc, lua_State* s, const HksObj* obj);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Interns a Lua state name string, assigns it, and notifies the GC write barrier if active.
// src: PC_PDB_2019 0x141a04730
void hksi_hks_setname(lua_State* s, const char* name) {
    size_t len = strlen(name);
    HksGlobal* g = s->m_global;
    void* istr = hkbInternal_hks_StringTable_internHashed(g->stringTable, s, name, len, stringHash_inline(name, len));
    s->name = istr;
    HksGC* gc = &s->m_global->gc;
    HksObj obj;
    obj.t = 4;
    obj.v = istr;
    if (gc->mode == 1) {
        hkbInternal_hks_GarbageCollector_writeBarrier(gc, s, &obj);
    }
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_setname

// @f4 0x141a049f0
namespace ns_hkbInternal_hksi_hks_getname {
namespace hkbInternal
{
	struct InternString
	{
		uint8_t unk00[0x14];
		char m_data[1];  // 14
	};

	struct lua_State
	{
		uint8_t unk00[0xA8];
		InternString* m_name;  // A8
	};

	const char* hksi_hks_getname(lua_State* s);

	// src: PC_PDB_2019 0x141a049f0
	const char* hksi_hks_getname(lua_State* s)
	{
		return s->m_name->m_data;
	}
}
}   // namespace ns_hkbInternal_hksi_hks_getname

// @f4 0x141a04a10
namespace ns_hkbInternal_hksi_hks_graphheap {
namespace hkbInternal {
struct lua_State;
namespace hks {
class HeapVisualizer {
public:
    HeapVisualizer(lua_State* s, const char* filename);
    virtual ~HeapVisualizer();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
}
void hksi_hks_graphheap(lua_State* s, const char* filename);
}

// src: PC_PDB_2019 0x141a04a10
void hkbInternal::hksi_hks_graphheap(lua_State* s, const char* filename) {
    hks::HeapVisualizer visualizer(s, filename);
}
}   // namespace ns_hkbInternal_hksi_hks_graphheap

// @f4 0x141a04a40
namespace ns_hkbInternal_hksi_hks_memorystats {
struct MemoryAllocationsByType
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();

    void* unk08_field;
    void* owner;
    void* buckets[0x17];
    void* buckets2[0x17];
};

extern void* hkbInternal_hks_MemoryAllocationsByType_vftable;
extern void* hkbInternal_hks_Visitor_vftable;

void hkbInternal_hks_Visitor_visit(MemoryAllocationsByType* self, void* owner);
void hkbInternal_hks_MemoryAllocationsByType_print(MemoryAllocationsByType* self, void* owner, void* visitor);
void hkbInternal_hks_Visitor_reset(MemoryAllocationsByType* self);

void hkbInternal_hksi_hks_memorystats(void* owner, void* visitor)
{
    MemoryAllocationsByType state;
    *(void**)&state = &hkbInternal_hks_MemoryAllocationsByType_vftable;
    state.unk08_field = 0;
    state.owner = owner;

    for (int i = 0; i < 0x17; ++i)
    {
        state.buckets[i] = 0;
        state.buckets2[i] = 0;
    }

    hkbInternal_hks_Visitor_visit(&state, owner);
    hkbInternal_hks_MemoryAllocationsByType_print(&state, owner, visitor);
    *(void**)&state = &hkbInternal_hks_Visitor_vftable;
    hkbInternal_hks_Visitor_reset(&state);
}
}   // namespace ns_hkbInternal_hksi_hks_memorystats

// @f4 0x141a04ad0
namespace ns_hkbInternal_hksi_lua_gethook {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
};


void* hkbInternal_hksi_lua_gethook(Object* apArg1)
{
    return apArg1->mc8;
}
}   // namespace ns_hkbInternal_hksi_lua_gethook

// @f4 0x141a04ae0
namespace ns_hkbInternal_hksi_lua_gethookcount {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned int unkd0;
    int value;
};
int hkbInternal_hksi_lua_gethookcount(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkbInternal_hksi_lua_gethookcount

// @f4 0x141a04af0
namespace ns_hkbInternal_hksi_lua_gethookmask {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    int value;
};
int hkbInternal_hksi_lua_gethookmask(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkbInternal_hksi_lua_gethookmask

// @f4 0x141a04b00
namespace ns_hkbInternal_hksi_lua_sethook {
struct Object;

struct Object
{
    uint8_t pad0[0xc8];
    void* mc8; // +0xc8
    int md0; // +0xd0
    int md4; // +0xd4
    int md8; // +0xd8
    uint8_t paddc[0x4];
    void* me0; // +0xe0
};


int hkbInternal_hksi_lua_sethook(Object* apArg1, void* apArg2, int apArg3, int apArg4)
{
    apArg1->md4 = apArg4;
    apArg1->me0 = 0;
    if (apArg2 != 0)
    {
        if (apArg3 != 0)
        {
            apArg1->md8 = 0;
            apArg1->mc8 = apArg2;
            apArg1->md0 = apArg3;
            return 1;
        }
    }
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    return 1;
}
}   // namespace ns_hkbInternal_hksi_lua_sethook

// @f4 0x141a04b50
namespace ns_hkbInternal_hksi_lua_getinfo {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct CallStackStub {
    uint8_t unk00[0x30];
};

struct ApiStackStub {
    HksObject* top;
    HksObject* base;
    uint8_t unk10[0x10];
};

struct lua_State {
    uint8_t unk00[0x18];
    CallStackStub m_callStack;
    ApiStackStub m_apistack;
    uint8_t unk68[0xe8 - 0x68];
};

struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int nparams;
    int ishksfunc;
    int linedefined;
    int lastlinedefined;
    char short_src[512];
    int callstack_level;
    int is_tail_call;
};

void hkss_stringCopy(char* dst, size_t size, const char* src);
int lua_getinfo_cfunction(lua_State* s, uint64_t value, lua_Debug* ar, const char* what);
int lua_getinfo_ifunction(lua_State* s, uint64_t value, lua_Debug* ar, const char* what);

namespace hks {
struct lua_State;
struct HksObject;
HksObject* getFunction(void* callStack, lua_State* s, int level);
}

extern "C" {
extern const char string_2[];
extern const char string_1786[];
extern const char string_1787[];
extern const char string_1788[];
}

// src: PC_PDB_2019 0x141a04b50
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar)
{
    HksObject func;
    if (*what == '>') {
        if (static_cast<int>(s->m_apistack.top - s->m_apistack.base) < 1) {
            return 0;
        }
        HksObject* top = s->m_apistack.top - 1;
        func = *top;
        what++;
        s->m_apistack.top = top;
        ar->is_tail_call = 0;
        ar->callstack_level = -1;
    } else {
        if (ar->is_tail_call != 0) {
            ar->what = string_1786;
            ar->source = string_1787;
            hkss_stringCopy(ar->short_src, 512, string_1788);
            ar->namewhat = string_2;
            ar->name = string_2;
            int pushLines = 0;
            int pushFunc = 0;
            for (; *what; what++) {
                if (*what == 'f') {
                    pushFunc = 1;
                } else if (*what == 'L') {
                    pushLines = 1;
                }
            }
            if (pushFunc) {
                HksObject* top = s->m_apistack.top;
                HksObject* next = top + 1;
                *(uint32_t*)top = 0;
                s->m_apistack.top = next;
            }
            if (pushLines) {
                HksObject* top = s->m_apistack.top;
                HksObject* next = top + 1;
                *(uint32_t*)top = 0;
                s->m_apistack.top = next;
            }
            return 1;
        }
        func = *reinterpret_cast<HksObject*>(hks::getFunction(&s->m_callStack, reinterpret_cast<hks::lua_State*>(s), ar->callstack_level));
    }

    switch (static_cast<uint32_t>(func.t) & 0xf) {
    case 9:
        return lua_getinfo_ifunction(s, func.v, ar, what);
    case 10:
        return lua_getinfo_cfunction(s, func.v, ar, what);
    }
    return 0;
}

}
}   // namespace ns_hkbInternal_hksi_lua_getinfo

// @f4 0x141a04ce0
namespace ns_hkbInternal_hksi_lua_getlocal {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        struct HksGlobal;

        struct ChunkHeader
        {
            ChunkHeader* m_next;
            size_t m_flags;
        };

        class CallStack
        {
        public:
            HksObject* getBase(lua_State* s, int level) const;

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            const void* m_current_lua_pc;
            const void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };
    }

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    struct lua_Debug
    {
        int event;
        const char* name;
        const char* namewhat;
        const char* what;
        const char* source;
        int currentline;
        int nups;
        int nparams;
        int ishksfunc;
        int linedefined;
        int lastlinedefined;
        char short_src[512];
        int callstack_level;
        int is_tail_call;
    };

    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    // getlocal (file-static in hks, so it has no symbol)
    const char* getlocal(lua_State* s, lua_Debug* ar, int n);

    // Pushes local n of the activation described by ar; returns its name (null if there is none).
    // src: PC_PDB_2019 0x141a04ce0
    const char* hksi_lua_getlocal(lua_State* s, lua_Debug* ar, int n)
    {
        const char* name = getlocal(s, ar, n);
        if (name)
        {
            hks_pushobject(s, *(s->m_callStack.getBase(s, ar->callstack_level) + (n - 1)));
        }
        return name;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_getlocal

// @f4 0x141a04d70
namespace ns_hkbInternal_hksi_lua_getstack {
// src: PC_PDB_2019 0x141a04d70
namespace hkbInternal {

struct lua_State;

struct lua_Debug {
	int event;
	const char* name;
	const char* namewhat;
	const char* what;
	const char* source;
	int currentline;
	int nups;
	int nparams;
	int ishksfunc;
	int linedefined;
	int lastlinedefined;
	char short_src[512];
	int callstack_level;
	int is_tail_call;
};

namespace hks {
struct CallStack {
	__int64 m_begin;
	__int64 m_pad;
	__int64 m_end;
	int getTailCallDepth(int) const;
};
}

struct lua_State {
	char pad0[16];
	void* m_global;
	hks::CallStack m_callStack;
	char pad1[0x100];
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar)
{
	ar->currentline = -1;
	ar->linedefined = -1;
	ar->lastlinedefined = -1;
	ar->namewhat = "";
	ar->name = 0;
	ar->what = 0;
	ar->source = 0;
	ar->nups = 0;
	ar->nparams = 0;
	ar->short_src[0] = 0;
	ar->callstack_level = -1;
	ar->is_tail_call = -1;

	if (level < 0)
		return 0;

	int n = (int)((s->m_callStack.m_end - s->m_callStack.m_begin) / 24);

	for (int i = n; i >= 0; --i) {
		int d = s->m_callStack.getTailCallDepth(i) + 1;
		if (level < d) {
			ar->callstack_level = i;
			ar->is_tail_call = (level > 0);
			return 1;
		}
		level -= d;
	}
	return 0;
}

}
}   // namespace ns_hkbInternal_hksi_lua_getstack

// @f4 0x141a04e70
namespace ns_hkbInternal_hksi_lua_getupvalue {
// src: PC_PDB_2019 0x141a04e70

struct TValue {
    int tt;
    int pad;
    uint64_t value;
};

struct TString {
    uint8_t unk00[0x14];
    char str[1];         // +0x14
};

struct UpVal {
    uint64_t unk00[4];
    TValue* v;           // +0x20
};

struct UpValNames {
    uint64_t unk00[3];
    int count;           // +0x18
    int pad1c;
    TString** names;     // +0x20
};

struct Proto {
    uint64_t unk00[2];
    uint16_t nups;       // +0x10
    uint16_t unk12[3];
    uint64_t unk18[6];
    UpValNames* upvalues; // +0x48
};

struct CClosure {
    uint64_t unk00[3];
    uint64_t env;        // +0x18
    int16_t nupvalues;   // +0x20
    int16_t unk22[3];
    uint64_t unk28;
    TValue upvalue[1];   // +0x30
};

struct LClosure {
    uint64_t unk00[2];
    Proto* p;            // +0x10
    uint64_t unk18[4];
    UpVal* upvals[1];    // +0x38
};

struct global_State {
    uint64_t unk00[57];
    TValue l_registry;   // +0x1c8
};

struct lua_State {
    uint64_t unk00[2];
    global_State* l_G;   // +0x10
    uint64_t unk18[6];
    TValue* top;         // +0x48
    TValue* base;        // +0x50
    uint64_t unk58[3];
    TValue l_gt;         // +0x70
    TValue env;          // +0x80
};

const char* hkbInternal_hksi_lua_getupvalue(lua_State* L, int funcindex, int n) {
    TValue* o;
    if (funcindex > -10000) {
        if (funcindex > 0) {
            o = L->base + funcindex - 1;
        } else {
            o = L->top + funcindex;
        }
    } else if (funcindex == -10000) {
        o = &L->l_G->l_registry;
    } else if (funcindex == -10002) {
        o = &L->l_gt;
    } else if (funcindex == -10001) {
        CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value);
        uint64_t env = func->env;
        o = &L->env;
        o->tt = 5;
        L->env.value = env;
    } else {
        CClosure* func = reinterpret_cast<CClosure*>(L->base[-1].value);
        o = &func->upvalue[(-10002 - funcindex) - 1];
    }

    int t = o->tt & 0xf;
    if (t == 10) {
        CClosure* c = reinterpret_cast<CClosure*>(o->value);
        if (n <= 0 || n > c->nupvalues) {
            return 0;
        }
        TValue* top = L->top;
        *top = c->upvalue[n - 1];
        L->top = top + 1;
        return "";
    }
    if (t == 9) {
        LClosure* lcl = reinterpret_cast<LClosure*>(o->value);
        Proto* p = lcl->p;
        if (n <= 0 || n > p->nups) {
            return 0;
        }
        TValue* top = L->top;
        *top = *lcl->upvals[n - 1]->v;
        L->top = top + 1;
        if (p->upvalues && p->upvalues->count) {
            return p->upvalues->names[n - 1]->str;
        }
        return "(*stripped)";
    }
    return 0;
}
}   // namespace ns_hkbInternal_hksi_lua_getupvalue

// @f4 0x141a04fd0
namespace ns_hkbInternal_hksi_lua_setlocal {
namespace hkbInternal {

struct HksObject
{
    unsigned int t;         // 0x00
    union
    {
        void* ptr;
        double n;
    } v;                    // 0x08
};

struct lua_State;
struct lua_Debug
{
    char pad00[0x240];
    int callstack_level;    // 0x240
};

namespace hks {

struct ChunkHeader { char pad[16]; };

struct ApiStack
{
    HksObject* m_top;       // 0x00
    HksObject* m_base;      // 0x08
    char pad10[0x20 - 0x10];
};

struct CallStack
{
    HksObject* getBase(lua_State* s, int level) const;
    char pad[0x30];
};

}

struct lua_State : public hks::ChunkHeader
{
    char pad10[8];
    hks::CallStack m_callStack;     // 0x18
    hks::ApiStack m_apistack;       // 0x48
};

const char* getlocal(lua_State* s, lua_Debug* ar, int n);

// src: PC_PDB_2019 0x141a04fd0
const char* hksi_lua_setlocal(lua_State* s, lua_Debug* ar, int n)
{
    HksObject* top = s->m_apistack.m_top;
    if ((int)(top - s->m_apistack.m_base) < 1)
        return 0;
    const char* name = getlocal(s, ar, n);
    if (name)
    {
        HksObject value = *(top - 1);
        s->m_apistack.m_top = top - 1;
        HksObject* base = s->m_callStack.getBase(s, ar->callstack_level);
        base[n - 1] = value;
    }
    return name;
}

}
}   // namespace ns_hkbInternal_hksi_lua_setlocal

// @f4 0x141a06020
namespace ns_hkbInternal_hks_MemoryManager_shutdown {
struct Node
{
    uint64_t unk00;
    Node* next;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Node* listA;
    uint64_t unk38;
    Node* listB;
    uint64_t unk48;
    uint64_t unk50;
};

void hkbInternal_hks_MemoryManager_SweepChunk(Container* self, Node* node);

void hkbInternal_hks_MemoryManager_shutdown(Container* self)
{
    self->unk50 = 0;

    Node* node = self->listA;
    while (node != 0)
    {
        Node* current = node;
        node = node->next;
        hkbInternal_hks_MemoryManager_SweepChunk(self, current);
    }

    node = self->listB;
    while (node != 0)
    {
        Node* current = node;
        node = node->next;
        hkbInternal_hks_MemoryManager_SweepChunk(self, current);
    }

    self->listA = 0;
    self->listB = 0;
    self->unk48 = 0;
}
}   // namespace ns_hkbInternal_hks_MemoryManager_shutdown

// @f4 0x141a060b0
namespace ns_hkbInternal_hks_MemoryManager_allocate {
// src: PC_PDB_2019 0x141a060b0
namespace hkbInternal {
namespace hks {
enum AllocTypes { AT_None };
struct ChunkHeader { unsigned long long m_bits; ChunkHeader* m_next; };
struct ChunkList { ChunkHeader* m_first; ChunkHeader* m_last; };
class MemoryManager {
public:
  void* m_allocator; void* m_allocatorUd; int m_chunkColor; unsigned long long m_used; unsigned long long m_high;
  ChunkList m_allocationList;
  void* allocateNoHeader(unsigned long long size, AllocTypes t);
  void* allocate(unsigned long long new_size, AllocTypes allocType);
};
void* MemoryManager::allocate(unsigned long long new_size, AllocTypes allocType)
{
  ChunkHeader* h = (ChunkHeader*)allocateNoHeader(new_size, allocType);
  if (h) {
    h->m_bits = (((new_size << 8) | (unsigned long long)(long long)allocType) << 2) | (unsigned long long)(long long)m_chunkColor;
    h->m_next = m_allocationList.m_last;
    m_allocationList.m_last = h;
    return h;
  }
  return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_MemoryManager_allocate

// @f4 0x141a06130
namespace ns_hkbInternal_hks_MemoryManager_allocateNonSweptMemory {
extern uint64_t hkbInternal_hks_MemoryManager_allocateNoHeader(uint64_t, uint64_t, uint32_t);

void hkbInternal_hks_MemoryManager_allocateNonSweptMemory(int64_t argument1,int64_t argument2,int argument3)
{
  uint64_t *value1;

  value1 = (uint64_t *)hkbInternal_hks_MemoryManager_allocateNoHeader((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(argument3));
  if (value1 != (uint64_t *)0x0) {
    *value1 = (((argument2 << 8) | (int64_t)argument3) << 2) | (int64_t)*(int *)(argument1 + 0x10);
  }
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryManager_allocateNonSweptMemory

// @f4 0x141a06180
namespace ns_hkbInternal_hks_MemoryManager_allocateNoHeader {
struct Stream
{
    void* (*read)(void* context, uint64_t offset, uint32_t flags, uint64_t size);
    void* context;
    uint64_t unk10;
    uint64_t position;
    uint64_t maxPosition;
};

void hkbInternal_hks_MemoryManager_allocateNoHeader(Stream* stream, uint64_t size)
{
    void* result = stream->read(stream->context, 0, 0, size);
    if (result != nullptr)
    {
        stream->position += size;
        uint64_t pos = stream->position;
        if (stream->maxPosition > pos)
            pos = stream->maxPosition;
        stream->maxPosition = pos;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryManager_allocateNoHeader

// @f4 0x141a061d0
namespace ns_hkbInternal_hks_MemoryManager_allocateMainState {
// src: PC_PDB_2019 0x141a061d0 (declaration types; members are read and written at byte offsets)

uint8_t* hkbInternal_hks_MemoryManager_allocateMainState(uint8_t* self)
{
    uint64_t t0;
    uint64_t r1;
    uint8_t* t2;
    int32_t t3;
    t0 = *(uint64_t*)(self + 0x8);
    r1 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t, uint32_t))*(uint8_t**)(self))(t0, 0, 0, 0xe8);
    t2 = *(uint8_t**)(self);
    if ((r1 != (uint64_t)0)) {
        *(uint64_t*)(self + 0x18) = (*(uint64_t*)(self + 0x18) + (uint64_t)0xe8);
        *(uint64_t*)(self + 0x20) = (*(uint64_t*)(self + 0x20) + (uint64_t)0xe8);
        t3 = *(int32_t*)(self + 0x10);
        *(uint64_t*)(self + 0x50) = r1;
        *(uint64_t*)((uint8_t*)(uint8_t*)r1) = ((uint64_t)(int64_t)t3 | (uint64_t)0x3a038);
        *(uint64_t*)((uint8_t*)(uint8_t*)r1 + 0x8) = ((uint64_t*)(self + 0x30))[0];
        *(uint64_t*)(self + 0x30) = r1;
        return (uint8_t*)r1;
    } else {
        return (uint8_t*)(uint64_t)0;
    }
}
}   // namespace ns_hkbInternal_hks_MemoryManager_allocateMainState

// @f4 0x141a06230
namespace ns_hkbInternal_hks_MemoryManager_initializeSweep {
// src: PC_PDB_2019 0x141a06230
void hkbInternal_hks_MemoryManager_initializeSweep(void* self) {
    void** head = (void**)((char*)self + 0x30);
    void* first = *head;
    *(void**)((char*)self + 0x40) = first;
    char* selfPtr = (char*)self + 0x38;
    *head = 0;
    *(void**)((char*)self + 0x48) = selfPtr;
}
}   // namespace ns_hkbInternal_hks_MemoryManager_initializeSweep

// @f4 0x141a06250
namespace ns_hkbInternal_hks_MemoryManager_sweep {
namespace hkbInternal { namespace hks {

class ChunkHeader { public:
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct ChunkList {
    ChunkHeader* m_head;
    ChunkHeader* m_tail;
};

class MemoryManager {
public:
    void* m_allocator;
    void* m_allocatorUd;
    unsigned __int64 m_chunkColor;
    unsigned __int64 m_used;
    unsigned __int64 m_highwatermark;
    ChunkList m_allocationList;
    ChunkList m_sweepList;
    ChunkHeader* m_lastKeptChunk;
    void* m_state;

    int sweep(int workToDo, int freeChunkCost, int traverseCost, int target);
    void SweepChunk(ChunkHeader* chunk);
};

// src: PC_PDB_2019 0x141a06250
int MemoryManager::sweep(int workToDo, int freeChunkCost, int traverseCost, int target)
{
    ChunkHeader* chunk = m_lastKeptChunk->m_next;
    while (chunk) {
        ChunkHeader* next = chunk->m_next;
        if (!(chunk->m_flags & 1)) {
            m_lastKeptChunk->m_next = next;
            workToDo -= freeChunkCost;
            SweepChunk(chunk);
        } else {
            workToDo -= traverseCost;
            m_lastKeptChunk = chunk;
            chunk->m_flags &= ~1ULL;
        }
        chunk = next;
        if (workToDo < target)
            return workToDo;
    }
    m_lastKeptChunk->m_next = m_allocationList.m_tail;
    m_allocationList.m_tail = m_sweepList.m_tail;
    m_sweepList.m_tail = 0;
    m_lastKeptChunk = 0;
    return workToDo;
}

}}
}   // namespace ns_hkbInternal_hks_MemoryManager_sweep

// @f4 0x141a06300
namespace ns_hkbInternal_hks_MemoryManager_SweepChunk {
namespace hkbInternal
{
struct hksInstruction { unsigned word; };

struct HksObject
{
    unsigned type;
    union { void* pointer; float number; int boolean; } value;
};

namespace hks
{
// Field names without symbol information are inferred.
class GenericChunkHeader
{
public:
    size_t flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

enum AllocTypes
{
    Table, HashNodes, TableArray, MethodChunk = 5, Constants, DebugData,
    Instructions = 10, ChildMethods, Thread = 14, StackValues, StackRecords
};

struct Metatable;
struct HashTable : ChunkHeader
{
    class Node;
    Metatable* metatable;
    unsigned tableFlags;
    unsigned hashMask;
    Node* nodes;
    HksObject* array;
    unsigned arrayCount;

    static size_t getHashPartBytes(unsigned count);
    static void* hashNodesToAllocation(Node* nodes, unsigned count);
};

class InternString;
struct Method : ChunkHeader
{
    template<class T> struct Array
    {
        unsigned count;
        T* data;
    };
    struct LocalInfo
    {
        InternString* name;
        int firstInstruction;
        int lastInstruction;
    };
    struct DebugInfo
    {
        int firstLine;
        int lastLine;
        Array<unsigned> lines;
        Array<InternString*> upvalueNames;
        InternString* source;
        InternString* name;
        Array<LocalInfo> locals;
    };
    static size_t sizeofDebugInfo(DebugInfo* debug)
    {
        return sizeof(*debug) + debug->lines.count * sizeof(unsigned) +
               debug->upvalueNames.count * sizeof(InternString*) +
               debug->locals.count * sizeof(LocalInfo);
    }

    unsigned short uiUnknown10; // meaning unknown
    unsigned short uiUnknown12; // meaning unknown
    unsigned char uiUnknown14; // meaning unknown
    unsigned char flags;
    Array<const hksInstruction> instructions;
    Array<HksObject> constants;
    Array<Method*> children;
    DebugInfo* debug;
};

class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* base;
        const hksInstruction* returnAddress;
        int tailCalls;
        int resultCount;
    };
    ActivationRecord* records;
    ActivationRecord* end;
    size_t capacity() const { return end - records; }
    ActivationRecord* current;
    const hksInstruction* currentInstruction;
    const hksInstruction* hookReturn;
    int hookLevel;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* allocation;
    size_t size() const { return limit - allocation; }
};

inline unsigned ApiStackBytes(const ApiStack& stack)
{
    if (!stack.allocation)
        return 0;
    return static_cast<unsigned>((stack.size() + 5) * sizeof(HksObject));
}
struct HksGlobal;
class MemoryManager
{
public:
    void release(void*, size_t, AllocTypes);
    void SweepChunk(ChunkHeader* objPtr);
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

namespace hks
{
// src: PC_PDB_2019 0x141a06300
void MemoryManager::SweepChunk(ChunkHeader* objPtr)
{
    const AllocTypes type = static_cast<AllocTypes>((objPtr->flags >> 2) & 255);
    const size_t size = objPtr->flags >> 10;
    switch (type)
    {
    case Table:
    {
        HashTable* table = static_cast<HashTable*>(objPtr);
        if (table->nodes)
        {
            const unsigned count = table->hashMask + 1;
            release(HashTable::hashNodesToAllocation(table->nodes, count),
                    HashTable::getHashPartBytes(count), HashNodes);
        }
        if (table->array)
            release(table->array, table->arrayCount * sizeof(HksObject), TableArray);
        break;
    }
    case MethodChunk:
    {
        Method* method = static_cast<Method*>(objPtr);
        if (method->instructions.data && !(method->flags & 8))
            release(const_cast<hksInstruction*>(method->instructions.data),
                    method->instructions.count * sizeof(hksInstruction), Instructions);
        if (method->constants.data)
            release(method->constants.data, method->constants.count * sizeof(HksObject), Constants);
        if (method->children.data)
            release(method->children.data, method->children.count * sizeof(Method*), ChildMethods);
        if (method->debug)
            release(method->debug, Method::sizeofDebugInfo(method->debug), DebugData);
        break;
    }
    case Thread:
    {
        lua_State* state = static_cast<lua_State*>(objPtr);
        if (state->m_apistack.allocation)
        {
            release(state->m_apistack.allocation, ApiStackBytes(state->m_apistack), StackValues);
        }
        if (state->m_callStack.records)
            release(state->m_callStack.records, state->m_callStack.capacity() * sizeof(CallStack::ActivationRecord), StackRecords);
        break;
    }
    }
    release(objPtr, size, type);
}
}
}
}   // namespace ns_hkbInternal_hks_MemoryManager_SweepChunk

// @f4 0x141a064d0
namespace ns_hkbInternal_hks_MemoryManager_release {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_MemoryManager_release(uint64_t *argument1,uint64_t argument2,int64_t argument3)
{
  argument1[3] = argument1[3] - argument3;
                     ((Callback4V)(*argument1))((uint64_t)(argument1[1]), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(0));
  return;
}
}   // namespace ns_hkbInternal_hks_MemoryManager_release

// @f4 0x141a064f0
namespace ns_hkbInternal_hks_InternString_getStringMemory {
struct Object;

struct Object
{
    uint8_t pad0[0x1b];
    unsigned char m1b; // +0x1b
};

void hkbInternal_hks_getMemoryNoSweep(void*, void*, int);

void hkbInternal_hks_InternString_getStringMemory(void* apArg1, Object* apArg2)
{
    hkbInternal_hks_getMemoryNoSweep(apArg1, &apArg2->m1b, 0x1c);
}
}   // namespace ns_hkbInternal_hks_InternString_getStringMemory

// @f4 0x141a06510
namespace ns_hkbInternal_hks_StringTable_removeItem {
namespace hkbInternal {

namespace hks {

struct InternString {
    unsigned __int64 m_flags;
    unsigned __int64 m_sizeAndFlags;
};

enum AllocTypes { ALLOC_STRING = 0x1c };

class MemoryManager {
public:
    void release(void* p, size_t size, AllocTypes type);
};

struct HksGlobal {
    MemoryManager m_memoryManager;
};

}

struct lua_State {
    char header[0x10];
    hks::HksGlobal* m_global;
};

namespace hks {

class StringTable {
public:
    InternString** m_data;
    unsigned int m_count;
    unsigned int m_mask;

    unsigned int removeItem(lua_State* s, unsigned int index);

private:
    int naturalPosition(unsigned int index) const;
};

// src: PC_PDB_2019 0x141a06510
unsigned int StringTable::removeItem(lua_State* s, unsigned int index)
{
    m_count--;
    InternString* removed = m_data[index];
    s->m_global->m_memoryManager.release(removed, (removed->m_sizeAndFlags & 0x3fffffffffffffffULL) + 0x1b, ALLOC_STRING);
    m_data[index] = 0;

    if (m_data[(index + 1) & m_mask] == 0)
        return index;

    unsigned int hole = index;
    unsigned int end = index + 2;
    while (m_data[end & m_mask] != 0)
        end++;

    unsigned int cur = end - 1;
    unsigned int low = index;
    while (cur > hole) {
        unsigned int natural = naturalPosition(cur);
        unsigned int mask = m_mask;
        bool wrapped = end >= mask + 1 || natural > cur;
        unsigned int endSlot = end & mask;
        bool direct = !wrapped && natural <= hole;
        bool before = wrapped && natural <= hole && natural > endSlot;
        bool across = wrapped && natural >= index && hole < endSlot;
        if (direct || before || across) {
            unsigned int dst = hole & mask;
            unsigned int src = cur & mask;
            m_data[dst] = m_data[src];
            m_data[src] = 0;
            hole = cur;
            cur = end;
            if (dst < low) {
                if (src >= low) {
                    for (unsigned int j = dst + 1; j < low; j++) {
                        InternString* str = m_data[j];
                        if (str && !(str->m_sizeAndFlags & 0x8000000000000000ULL))
                            str->m_flags |= 1;
                    }
                    low = dst;
                }
            } else if (src < low) {
                InternString* str = m_data[dst];
                if (!(str->m_sizeAndFlags & 0x8000000000000000ULL))
                    str->m_flags |= 1;
            }
        }
        cur--;
    }
    return low;
}

}

}
}   // namespace ns_hkbInternal_hks_StringTable_removeItem

// @f4 0x141a06710
namespace ns_hkbInternal_hks_StringTable_naturalPosition {
uint32_t hkbInternal_hks_StringTable_naturalPosition(int64_t *argument1,uint32_t argument2)
{
  return *(uint32_t *)(*(int64_t *)
                    (*argument1 + (uint64_t)(*(uint32_t *)((int64_t)argument1 + 0xc) & argument2) * 8) +
                  0x10) & *(uint32_t *)((int64_t)argument1 + 0xc);
}
}   // namespace ns_hkbInternal_hks_StringTable_naturalPosition

// @f4 0x141a06740
namespace ns_hkbInternal_hks_StringTable_internHashed {
void hkbInternal_hks_StringTable_real_intern_inplace(void* a, void* b, void* c, void* d, void* e, uint32_t f);

void hkbInternal_hks_StringTable_internHashed(void* a, void* b, void* c, void* d, uint32_t stackArg)
{
    hkbInternal_hks_StringTable_real_intern_inplace(a, b, 0, c, d, stackArg);
}
}   // namespace ns_hkbInternal_hks_StringTable_internHashed

// @f4 0x141a06770
namespace ns_hkbInternal_hks_StringTable_const_intern_inplace {
struct Arg
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};
void hkbInternal_hks_StringTable_real_intern_inplace(void*,void*,void*,void*,void*,uint32_t);

void hkbInternal_hks_StringTable_const_intern_inplace(void* arg0, void* arg1, Arg* arg2, void* arg3)
{
    uint32_t value = arg2->unk10;
    hkbInternal_hks_StringTable_real_intern_inplace(arg0, arg1, (void*)arg2, (void*)&arg2->unk14, arg3, value);
}
}   // namespace ns_hkbInternal_hks_StringTable_const_intern_inplace

// @f4 0x141a067a0
namespace ns_hkbInternal_hks_StringTable_intern_inplace {
namespace hkbInternal {
namespace hks {

struct InternString_141a067a0 {
    uint8_t pad00[8];
    size_t length;
    uint32_t hash;
    char data[1];
};

struct StringTable {
    InternString_141a067a0* intern_inplace(void* s, InternString_141a067a0* istr, size_t len);
};

extern "C" {
InternString_141a067a0* __fastcall hkbInternal_hks_StringTable_real_intern_inplace(
    StringTable* self, void* s, InternString_141a067a0* istr, const char* str, size_t len, uint32_t hash);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Computes the hash of an in-place InternString buffer and inserts it into the string table.
// src: PC_PDB_2019 0x141a067a0
InternString_141a067a0* StringTable::intern_inplace(void* s, InternString_141a067a0* istr, size_t len) {
    const char* str = istr->data;
    uint32_t h = stringHash_inline(str, len);
    istr->length = len;
    istr->hash = h;
    return hkbInternal_hks_StringTable_real_intern_inplace(this, s, istr, str, len, h);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StringTable_intern_inplace

// @f4 0x141a06a10
namespace ns_hkbInternal_hks_StringTable_internPinned {
namespace hkbInternal {
namespace hks {

struct InternString {
    uint8_t pad00[8];
    uint64_t lenAndFlags;
};

struct StringTable {
    uint8_t pad00[0x10];
    void* pinnedList;

    InternString* internPinned(void* s, const char* str, size_t len);
};

extern "C" {
InternString* __fastcall hkbInternal_hks_StringTable_internHashed(StringTable* self, void* s, const char* str, size_t len, uint32_t hash);
void __fastcall hkbInternal_hks_StringPinner_pin(void* list, InternString* istr);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Interns a string and pins it in the string table if not already pinned.
// src: PC_PDB_2019 0x141a06a10
InternString* StringTable::internPinned(void* s, const char* str, size_t len) {
    uint32_t h = stringHash_inline(str, len);
    InternString* istr = hkbInternal_hks_StringTable_internHashed(this, s, str, len, h);
    if ((istr->lenAndFlags & 0x8000000000000000ULL) == 0) {
        hkbInternal_hks_StringPinner_pin(this->pinnedList, istr);
    }
    return istr;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StringTable_internPinned

// @f4 0x141a06c90
namespace ns_hkbInternal_hks_StringTable_init {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
namespace hks
{

enum AllocTypes
{
    ALLOC_TYPE_29 = 0x1d
};

class MemoryManager
{
public:
    void* allocateNoHeader(uint64_t size, AllocTypes type);
};

struct StringTable
{
    void* entries;
    uint32_t unknown008;
    uint32_t unknown00c;
    void* unknown010;
};

}

struct lua_State
{
    uint8_t unknown000[0x10];
    hks::MemoryManager* memoryManager;
};

}

void hkbInternal_hks_StringTable_init(hkbInternal::hks::StringTable* object, hkbInternal::lua_State* state, unsigned int count)
{
    object->unknown008 = 0;
    object->unknown00c = count - 1;
    hkbInternal::hks::MemoryManager* manager = state->memoryManager;
    uint64_t size = (uint64_t)count * 8;
    void* entries = manager->allocateNoHeader(size, hkbInternal::hks::ALLOC_TYPE_29);
    object->entries = entries;
    memset(entries, 0, size);
    object->unknown010 = 0;
}
}   // namespace ns_hkbInternal_hks_StringTable_init

// @f4 0x141a06cf0
namespace ns_hkbInternal_hks_StringTable_pushPinnedStack {
namespace hkbInternal {
struct lua_State;
namespace hks {

class InternString;

class StringPinner
{
public:
    struct Node
    {
        InternString* m_strings[0x20];
        Node* m_next;
    };

    lua_State* m_state;
    StringPinner* m_prev;
    InternString** m_nextStringsPlace;
    Node m_firstNode;
    Node* m_currentNode;
};

void* tryGetMemoryNoHeader(lua_State* s, unsigned __int64 size, unsigned int tag);

class StringTable
{
public:
    InternString** m_data;
    unsigned int m_count;
    unsigned int m_mask;
    StringPinner* m_pinnedStrings;

    StringPinner* pushPinnedStack(lua_State* s);
};

// src: PC_PDB_2019 0x141a06cf0
StringPinner* StringTable::pushPinnedStack(lua_State* s)
{
    StringPinner* pinner = (StringPinner*)tryGetMemoryNoHeader(s, sizeof(StringPinner), 0x1e);
    if (pinner)
    {
        StringPinner* prev = m_pinnedStrings;
        pinner->m_state = s;
        pinner->m_firstNode.m_next = 0;
        pinner->m_prev = prev;
        pinner->m_currentNode = &pinner->m_firstNode;
        pinner->m_nextStringsPlace = pinner->m_firstNode.m_strings;
        m_pinnedStrings = pinner;
    }
    return pinner;
}

}
}
}   // namespace ns_hkbInternal_hks_StringTable_pushPinnedStack

// @f4 0x141a06d60
namespace ns_hkbInternal_hks_StringTable_popPinnedStack {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_MemoryManager_release(void*, void*, int, int);
void hkbInternal_hks_StringPinner_dtor(void*, void*);

void hkbInternal_hks_StringTable_popPinnedStack(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m10->m8;
    hkbInternal_hks_StringPinner_dtor(apArg1->m10, apArg2);
    hkbInternal_hks_MemoryManager_release(apArg2->m10, apArg1->m10, 0x128, 0x1e);
    apArg1->m10 = (Object2*)value;
}
}   // namespace ns_hkbInternal_hks_StringTable_popPinnedStack

// @f4 0x141a06dc0
namespace ns_hkbInternal_hks_StringTable_shutdown {
void hkbInternal_hks_MemoryManager_release(__int64, __int64, __int64, int);

void hkbInternal_hks_StringTable_shutdown(__int64 obj, __int64 obj2)
{
    __int64 cursor;
    __int64 count;
    __int64 value2;
    __int64 ptr;
    __int64 value3;
    unsigned int value = (unsigned int)*(int*)((char*)obj + 0xc) + 1;
    if (value != 0) {
        cursor = 0;
        count = value;
        value2 = -9223372036854775807 - 1;
        do {
            ptr = *(__int64*)((char*)cursor + *(__int64*)obj);
            if (ptr != 0) {
                value3 = *(__int64*)((char*)ptr + 8);
                if ((value2 & value3) == 0) {
                    hkbInternal_hks_MemoryManager_release(*(__int64*)((char*)obj2 + 0x10), ptr, (value3 & 4611686018427387903) + 27, 28);
                }
            }
            cursor += 8;
            --count;
        } while (count != 0);
    }
    hkbInternal_hks_MemoryManager_release(*(__int64*)((char*)obj2 + 0x10), *(__int64*)obj, (__int64)((unsigned int)*(int*)((char*)obj + 0xc) + 1) << 3, 29);
}
}   // namespace ns_hkbInternal_hks_StringTable_shutdown

// @f4 0x141a06e80
namespace ns_hkbInternal_hks_StringTable_profileDumpAllocations {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?profileDumpAllocations@StringTable@hks@hkbInternal@@QEBA_KPEAUlua_State@3@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		unsigned __int64 profileDumpAllocations(hkbInternal::lua_State * s) const;
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class InternString : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		unsigned __int64 m_lengthbits;
		unsigned int m_hash;
		char m_data[30];
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
    unsigned __int64 StringTable::profileDumpAllocations(hkbInternal::lua_State* s) const
    {
        unsigned __int64 total = (unsigned __int64)(m_mask + 1) * 8;
        for (unsigned int i = 0; i < m_mask + 1; ++i) {
            InternString* str = m_data[i & m_mask];
            if (str) {
                unsigned __int64 bits = str->m_lengthbits;
                if ((bits & 0x8000000000000000ULL) == 0) {
                    total = total + 0x1b + (bits & 0x3fffffffffffffffULL);
                }
            }
        }
        return total;
    }
}}
}   // namespace ns_hkbInternal_hks_StringTable_profileDumpAllocations

// @f4 0x141a06f10
namespace ns_hkbInternal_hks_StringTable_real_intern_inplace {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct GenericChunkHeader {
  unsigned long long m_flags;
};
struct ChunkHeader : GenericChunkHeader {
  ChunkHeader *m_next;
};
class InternString : public GenericChunkHeader {
public:
  static InternString *getStringMemory(lua_State *, size_t);
  static const unsigned long long STATIC_BIT_MASK = 1ULL << 63;
  static const unsigned long long COMPILER_BIT_MASK = 1ULL << 62;
  unsigned long long m_lengthbits;
  unsigned m_hash;
  char m_data[30];
  bool equals(const char *bytes, size_t length, unsigned hash) const {
    if (m_hash != hash || (m_lengthbits & ~(STATIC_BIT_MASK | COMPILER_BIT_MASK)) != length)
      return false;
    if (!length)
      return true;
    size_t i = 0;
    do {
      if (m_hash != hash || bytes[i] != m_data[i])
        return false;
      ++i;
    } while (i < length);
    return true;
  }
};
enum AllocTypes { StringPinnerNode = 31 };
class MemoryManager {
  void *(*m_allocator)(void *, void *, size_t, size_t);
  void *m_allocatorUd;
  int m_chunkColor;
  size_t m_used, m_highwatermark;
  ChunkHeader m_allocationList, m_sweepList;
  ChunkHeader *m_lastKeptChunk;
  lua_State *m_state;

public:
  void release(void *, size_t, AllocTypes);
};
struct GarbageCollector {
  char collectionState[0x60];
  unsigned m_phase;
  bool isSweeping() const { return m_phase >= 2 && m_phase <= 4; }
};
struct HksGlobal {
  MemoryManager m_memory;
  GarbageCollector m_collector;
};
} // namespace hks
struct lua_State : hks::ChunkHeader {
  hks::HksGlobal *m_global;
};

namespace hks {
class StringTable {
  InternString **m_data;
  unsigned m_count, m_mask;
  void grow(lua_State *s);
  InternString *real_intern_inplace(lua_State *s, InternString *new_str, const char *data,
                                    size_t length, unsigned hash);
  size_t index(unsigned hash) const { return size_t(hash) & size_t(m_mask); }
};

// src: PC_PDB_2019 0x141a06f10
InternString *StringTable::real_intern_inplace(lua_State *s, InternString *new_str,
                                               const char *data, size_t length, unsigned hash) {
  for (unsigned probe = hash; InternString *entry = m_data[index(probe)]; ++probe) {
    if (entry->equals(data, length, hash)) {
      if (s->m_global->m_collector.isSweeping() &&
          !(entry->m_lengthbits & InternString::STATIC_BIT_MASK))
        entry->m_flags |= 1;
      return entry;
    }
  }
  if (m_count + 1 > (m_mask + 1) / 2)
    grow(s);
  if (!new_str) {
    new_str = InternString::getStringMemory(s, length);
    new_str->m_lengthbits = length;
    new_str->m_hash = hash;
    memcpy(new_str->m_data, data, length);
    new_str->m_data[length] = 0;
  }
  ++m_count;
  unsigned probe = new_str->m_hash;
  while (m_data[index(probe)])
    ++probe;
  m_data[index(probe)] = new_str;
  return new_str;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StringTable_real_intern_inplace

// @f4 0x141a07080
namespace ns_hkbInternal_hks_StringTable_grow {
namespace hkbInternal {
struct lua_State;
namespace hks {
enum AllocTypes {};
class MemoryManager;
class StringTable;
}
}
namespace hkbInternal {
namespace hks {
class MemoryManager {
public:
    void * allocateNoHeader(unsigned __int64, hkbInternal::hks::AllocTypes);
    void release(void *, unsigned __int64, hkbInternal::hks::AllocTypes);
};
class StringTable {
private:
    void grow(hkbInternal::lua_State * s);
};
}
}

// src: PC_PDB_2019 0x141a07080
void hkbInternal::hks::StringTable::grow(hkbInternal::lua_State * s)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)s;
    uint64_t v1;
    int64_t *v2;
    uint64_t *v3;
    int64_t v4;
    int64_t v5;
    int64_t v6;
    uint8_t *v7;
    uint32_t v8;
    uint64_t _Var9;
    int64_t *v10;
    uint64_t v11;
    uint32_t v12;

    v2 = *(int64_t **)self;
    v12 = *(int *)(self + 0xc) + 1;
    _Var9 = (uint64_t)(v12 * 2) << 3;
    v7 = ((uint8_t *)(((hkbInternal::hks::MemoryManager *)(*(uint8_t **)(a1 + 0x10)))->allocateNoHeader(_Var9, (hkbInternal::hks::AllocTypes)(0x1d))));
    *(uint8_t **)self = v7;
    memset(v7,0,_Var9);
    *(uint32_t *)(self + 0xc) = v12 * 2 - 1;
    for (v8 = 0; v8 < *(uint32_t *)(*(int64_t *)(a1 + 0x10) + 0x18c); v8 = v8 + 1) {
        v3 = (uint64_t *)v2[(uint64_t)v8];
        if ((v3 != (uint64_t *)0x0) && ((v3[1] & 0x8000000000000000) == 0)) {
            *v3 = *v3 | 1;
        }
    }
    *(uint32_t *)(*(int64_t *)(a1 + 0x10) + 0x18c) = 0;
    if (v12 != 0) {
        v10 = v2;
        v11 = (uint64_t)v12;
        do {
            v4 = *v10;
            if (v4 != 0) {
                v8 = *(uint32_t *)(v4 + 0x10);
                v1 = *(uint32_t *)(self + 0xc);
                v5 = *(int64_t *)self;
                v6 = *(int64_t *)(v5 + (uint64_t)(v8 & v1) * 8);
                while (v6 != 0) {
                    v8 = v8 + 1;
                    v6 = *(int64_t *)(v5 + (uint64_t)(v8 & v1) * 8);
                }
                *(int64_t *)(v5 + (uint64_t)(v8 & v1) * 8) = v4;
            }
            v10 = v10 + 1;
            v11 = v11 - 1;
        } while (v11 != 0);
    }
    ((hkbInternal::hks::MemoryManager *)(*(uint8_t **)(a1 + 0x10)))->release((void *)((uint8_t *)(v2)), (uint64_t)v12 << 3, (hkbInternal::hks::AllocTypes)(0x1d));
    return;
}
}   // namespace ns_hkbInternal_hks_StringTable_grow

// @f4 0x141a071b0
namespace ns_hkbInternal_hks_StaticStringCache_initialize {
namespace hkbInternal {

struct lua_State;

namespace hks {

class InternString
{
public:
    char pad0[8];
    uint64_t lengthAndHash;     // 0x08
    char pad10[0x38 - 0x10];
};

class StringTable
{
public:
    InternString* const_intern_inplace(lua_State* s, InternString* str, uint64_t len);
    char pad[0x10];
};

}

struct HksGlobal { char pad[0x1a8]; hks::StringTable m_stringTable; };

struct lua_State
{
    char pad0[0x10];
    HksGlobal* m_global;     // 0x10
};

struct HksObject
{
    int type;
    union { void* p; } v;
};

}

extern hkbInternal::hks::InternString hkbInternal_hks_StaticStringCache_s_strings[41];

namespace hkbInternal { namespace hks {

class StaticStringCache
{
public:
    void initialize(lua_State* s);
    HksObject m_objects[41];
};

// src: PC_PDB_2019 0x141a071b0
void StaticStringCache::initialize(lua_State* s)
{
    for (int i = 0; i < 41; ++i)
    {
        InternString* str = &hkbInternal_hks_StaticStringCache_s_strings[i];
        InternString* interned = s->m_global->m_stringTable.const_intern_inplace(s, str, str->lengthAndHash & 0x3fffffffffffffffULL);
        m_objects[i].type = 4;
        m_objects[i].v.p = interned;
    }
}

}}
}   // namespace ns_hkbInternal_hks_StaticStringCache_initialize

// @f4 0x141a07250
namespace ns_hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class Metatable;
        class StructInst;
        struct HashTable;

        enum Metamethod
        {
            HKS_METAMETHOD_INDEX = 0
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, StructInst* mt, Metamethod m);
        HksObject HKS_METATABLE_GET(const lua_State* s, HashTable* mt, Metamethod m);

        // Looks metamethod m up in a metatable, which is a struct prototype (tagged with bit 0) or a table.
        // src: PC_PDB_2019 0x141a07250
        HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod m)
        {
            if (reinterpret_cast<size_t>(mt) & 1)
            {
                return HKS_METATABLE_GET(s, reinterpret_cast<StructInst*>(reinterpret_cast<size_t>(mt) & ~size_t(1)), m);
            }
            return HKS_METATABLE_GET(s, reinterpret_cast<HashTable*>(mt), m);
        }
    }
}
}   // namespace ns_hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal

// @f4 0x141a072a0
namespace ns_hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal_2 {
// src: PC_PDB_2019 0x141a072a0
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
struct HashTable { HksObject getByString(HksObject key) const; };
struct HksGlobal { char pad[0x208]; HksObject m_metaNames[1]; };
}
struct ChunkHeader { char pad[0x10]; };
struct lua_State : ChunkHeader { hks::HksGlobal* m_global; };
namespace hks {
HksObject HKS_METATABLE_GET(const lua_State* s, HashTable* mt, int m)
{
  HksObject* names = s->m_global->m_metaNames;
  return mt->getByString(names[m]);
}
}
}
}   // namespace ns_hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal_2

// @f4 0x141a07300
namespace ns_hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal_3 {
namespace hkbInternal
{
    struct HksObject;
}

extern const hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal
{
    struct HksObject;
    union HksValue;
    struct lua_State;

    namespace hks
    {
        class InternString;
        class StructInst;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct HksClosure;

        enum Metamethod
        {
            M_MODE = 0,
            M_INDEX = 1,
            M_NEWINDEX = 2,
            M_ADD = 3,
            M_SUB = 4,
            M_MUL = 5,
            M_DIV = 6,
            M_MOD = 7,
            M_POW = 8,
            M_CONCAT = 9,
            M_LEN = 10,
            M_UNM = 11,
            M_LE = 12,
            M_EQ = 13,
            M_LT = 14,
            M_GC = 15,
            M_CALL = 0x10,
            M_VIZ = 0x11,
            M_SELF = 0x12,
            N_METAMETHODS = 0x13
        };

        class ChunkHeader
        {
        public:
            uint64_t m_flags;
            ChunkHeader* m_next;
        };

        class StructSlot
        {
        public:
            InternString* m_name;
            unsigned short m_protoIndex;
            unsigned char m_type;
            unsigned int m_specialSlot;
            unsigned char m_slotIndex;
            unsigned char m_slotPosIndex;
        };

        class StructProto
        {
        public:
            const StructSlot* findSlot(InternString* name) const
            {
                for (size_t i = 0; i < m_slotsSize; ++i)
                {
                    if (m_slots[i].m_name == name)
                        return &m_slots[i];
                }
                return 0;
            }

            size_t m_slotsSize;
            int m_hasMeta;
            int m_hasBacking;
            int m_isForward;
            unsigned short m_protoIndex;
            InternString* m_name;
            StructSlot m_slots[1];
        };
    }

    union HksValue
    {
        hks::cclosure* cClosure;
        hks::HksClosure* closure;
        hks::UserData* userData;
        hks::HashTable* table;
        hks::StructInst* tstruct;
        hks::InternString* str;
        lua_State* thread;
        void* ptr;
        float number;
        unsigned int native;
        int boolean;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    namespace hks
    {
        struct HashTable
        {
            HksObject getByString(HksObject name) const;
        };

        class StructInst : public ChunkHeader
        {
        public:
            const StructProto* getProto() const
            {
                return static_cast<const StructProto*>(m_slotStorage[1].ptr);
            }

            HashTable* getBackTable() const
            {
                return m_slotStorage[3].table;
            }

            unsigned int getValueTypePosOffset(size_t index) const
            {
                // Q14: mask the low three bits of the register index to address
                // the block's tag byte directly.
                return reinterpret_cast<const unsigned char*>(&m_slotStorage[index & ~static_cast<size_t>(7)])[index & 7] & 0xf;
            }

            HksObject getPosOffset(size_t index) const
            {
                HksObject result;
                result.t = getValueTypePosOffset(index);
                result.v = m_slotStorage[index];
                return result;
            }

            HksObject getByString(const StructProto* proto, HksObject key) const
            {
                // Q14: copy getPosOffset through a local result to match the
                // stack-slot transfer before writing the hidden return slot.
                HksObject result;
                const StructSlot* slot = proto->findSlot(key.v.str);
                if (slot)
                {
                    result = getPosOffset(slot->m_slotPosIndex);
                    return result;
                }
                HashTable* backTable = getBackTable();
                if (backTable)
                    return backTable->getByString(key);
                return hkbInternal_hks_NilValue;
            }

            HksValue m_slotStorage[2];
        };

        class StaticStringCache
        {
        public:
            HksObject getRegister(int index) const
            {
                return m_objects[index];
            }

            HksObject m_objects[41];
        };

        struct HksGlobal
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
            uint64_t unk68;
            uint64_t unk70;
            uint64_t unk78;
            uint64_t unk80;
            uint64_t unk88;
            uint64_t unk90;
            uint64_t unk98;
            uint64_t unkA0;
            uint64_t unkA8;
            uint64_t unkB0;
            uint64_t unkB8;
            uint64_t unkC0;
            uint64_t unkC8;
            uint64_t unkD0;
            uint64_t unkD8;
            uint64_t unkE0;
            uint64_t unkE8;
            uint64_t unkF0;
            uint64_t unkF8;
            uint64_t unk100;
            uint64_t unk108;
            uint64_t unk110;
            uint64_t unk118;
            uint64_t unk120;
            uint64_t unk128;
            uint64_t unk130;
            uint64_t unk138;
            uint64_t unk140;
            uint64_t unk148;
            uint64_t unk150;
            uint64_t unk158;
            uint64_t unk160;
            uint64_t unk168;
            uint64_t unk170;
            uint64_t unk178;
            uint64_t unk180;
            uint64_t unk188;
            uint64_t unk190;
            uint64_t unk198;
            uint64_t unk1A0;
            uint64_t unk1A8;
            uint64_t unk1B0;
            uint64_t unk1B8;
            uint64_t unk1C0;
            uint64_t unk1C8;
            uint64_t unk1D0;
            uint64_t unk1D8;
            uint64_t unk1E0;
            uint64_t unk1E8;
            uint64_t unk1F0;
            uint64_t unk1F8;
            uint64_t unk200;
            StaticStringCache m_staticStringCache;
        };

        HksObject HKS_METATABLE_GET(const lua_State* s, StructInst* mt, Metamethod m);
    }

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    // src: PC_PDB_2019 0x141a07300
    HksObject hks::HKS_METATABLE_GET(const lua_State* s, hks::StructInst* mt, hks::Metamethod m)
    {
        // Q14: bind key and proto to locals before calling getByString so
        // proto->m_slotsSize schedules before the key stack copy while keeping
        // the original register allocation.
        HksObject key = s->m_global->m_staticStringCache.getRegister(m);
        const hks::StructProto* proto = mt->getProto();
        return mt->getByString(proto, key);
    }
}
}   // namespace ns_hkbInternal_hks_HKS_METATABLE_GET_hkbScriptInternal_3

// @f4 0x141a07420
namespace ns_hkbInternal_hks_CallStack_grow {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?grow@CallStack@hks@hkbInternal@@AEAAXPEAUlua_State@3@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	enum AllocTypes {};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		struct ActivationRecord
		{
			hkbInternal::HksObject* m_base;
			const hkbInternal::hksInstruction* m_returnAddress;
			short m_tailCallDepth;
			short m_numVarargs;
			int m_numExpectedReturns;
		};
	private:
		void grow(hkbInternal::lua_State * s);
	public:
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void release(void * unused, unsigned __int64 size, hkbInternal::hks::AllocTypes AllocType);
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal { namespace hks {
	void * getMemoryNoHeader(hkbInternal::lua_State * s, unsigned __int64 size, hkbInternal::hks::AllocTypes allocType);
}}
// ref: Lua 5.1.5 ldo.c luaD_growstack (MIT), the base of Havok Script
void hkbInternal::hks::CallStack::grow(hkbInternal::lua_State * s)
{
    int used = (int)(m_current - m_records) + 1;
    unsigned __int64 oldBytes = m_records == 0 ? 0 : (unsigned __int64)(m_lastrecord - m_records) * sizeof(ActivationRecord);
    int newCount = used * 2;
    m_lastrecord = m_records;
    ActivationRecord* recs = (ActivationRecord*)hkbInternal::hks::getMemoryNoHeader(s, (unsigned __int64)newCount * sizeof(ActivationRecord), (hkbInternal::hks::AllocTypes)16);
    ActivationRecord* old = m_records;
    memcpy(recs, old, (__int64)used * sizeof(ActivationRecord));
    m_records = recs;
    m_lastrecord = recs + newCount;
    m_current = recs + (used - 1);
    s->m_global->m_memory.release(old, oldBytes, (hkbInternal::hks::AllocTypes)16);
}
}   // namespace ns_hkbInternal_hks_CallStack_grow

// @f4 0x141a07540
namespace ns_hkbInternal_hks_CallStack_createArgTable {
namespace hkbInternal {

struct lua_State;

union HksValue
{
    void* ptr;
    float number;
};

struct HksObject
{
    unsigned int t;         // 0x00
    HksValue v;             // 0x08
};

namespace hks {

struct HksClosure;

struct HksGlobal
{
    char pad00[0x348];
    HksObject argCountKey;  // 0x348
};

struct HashTable
{
    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    void arrayInserts(lua_State* s, unsigned int start, unsigned int count, HksObject* values);
    void tableInsert(lua_State* s, const HksObject* key, const HksObject* value);
};

}

struct lua_State
{
    char pad00[0x10];
    hks::HksGlobal* m_global;   // 0x10
};

namespace hks {

struct ActivationRecord
{
    char pad00[0x12];
    short numArgs;              // 0x12
};

class CallStack
{
public:
    void createArgTable(lua_State* s, HksClosure* closure, HksObject* destination, HksObject* args);

    ActivationRecord* m_records;        // 0x00
    ActivationRecord* m_lastrecord;     // 0x08
    ActivationRecord* m_current;        // 0x10
};

// src: PC_PDB_2019 0x141a07540
void CallStack::createArgTable(lua_State* s, HksClosure* closure, HksObject* destination, HksObject* args)
{
    int n = m_current->numArgs;
    HashTable* table = HashTable::Create(s, n, 1);
    destination->t = 5;
    destination->v.ptr = table;
    HksObject count;
    count.t = 3;
    count.v.number = (float)n;
    table->tableInsert(s, &s->m_global->argCountKey, &count);
    table->arrayInserts(s, 1, n, args);
}

}
}
}   // namespace ns_hkbInternal_hks_CallStack_createArgTable

// @f4 0x141a075f0
namespace ns_hkbInternal_hks_CallStack_init {
// src: PC_PDB_2019 0x141a075f0
struct lua_State;
struct ActivationRecord { char pad[0x18]; };
struct CallStack {
  ActivationRecord* m_records;
  ActivationRecord* m_lastrecord;
  ActivationRecord* m_current;
  const void* m_current_lua_pc;
  const void* m_x20;
  int m_y28;
};
void* hkbInternal_hks_getMemoryNoHeader(lua_State* L, unsigned long long size, int type);
void hkbInternal_hks_CallStack_init(CallStack* self, lua_State* callingState)
{
  void* mem = hkbInternal_hks_getMemoryNoHeader(callingState, 0xc0, 16);
  self->m_y28 = -2;
  self->m_records = (ActivationRecord*)mem;
  self->m_lastrecord = self->m_records + 8;
  self->m_current = self->m_records - 1;
}
}   // namespace ns_hkbInternal_hks_CallStack_init

// @f4 0x141a07640
namespace ns_hkbInternal_hks_CallStack_initApiStack {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x320];
    unsigned char m320; // +0x320
};

struct Object2
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    void* m50; // +0x50
    void* m58; // +0x58
    void* m60; // +0x60
};

Object* hkbInternal_hks_getMemoryNoHeader(void*, uint32_t, int);
void memset_2(Object*, unsigned int, int);

void hkbInternal_hks_CallStack_initApiStack(void* apArg1, void* __restrict apArg2, Object2* apArg3)
{
    Object* result;
    result = (Object*)(hkbInternal_hks_getMemoryNoHeader(apArg2, 0x370, 0xf));
    memset_2(result, 0, 0x370);
    apArg3->m50 = result;
    apArg3->m48 = result;
    apArg3->m58 = &result->m320;
    apArg3->m60 = result;
}
}   // namespace ns_hkbInternal_hks_CallStack_initApiStack

// @f4 0x141a076a0
namespace ns_hkbInternal_hks_CallStack_growApiStack {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct lua_State;

namespace hks {

enum AllocTypes {
    ALLOC_API_STACK = 0x0F
};

extern "C" void* hkbInternal_hks_getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);
extern "C" void hkbInternal_hks_MemoryManager_release(void* self, void* ptr, size_t size, AllocTypes type);
extern "C" void* memcpy_2(void* dst, const void* src, size_t size);
extern "C" void* memset_2(void* dst, int value, size_t size);

struct HksGlobal {
    uint8_t pad00[0x10];
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    union { HksObject* alloc_top; HksObject* volatile vol_alloc_top; };
    HksObject* bottom;
};

struct UpValue {
    uint8_t pad00[0x20];
    HksObject* m_value;
    UpValue* m_next;
};

class CallStack {
public:
    struct ActivationRecord {
        HksObject* m_base;
        uint64_t field08;
        uint64_t field10;
    };

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const void* m_current_lua_pc;
    const void* m_hook_return_addr;
    int m_hook_level;

    void growApiStack(lua_State* s, int extra);
};

}

struct lua_State {
    uint8_t pad00[0x10];
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
};

namespace hks {

// src: PC_PDB_2019 0x141a076a0
void CallStack::growApiStack(lua_State* s, int extra) {
    int newCount = static_cast<int>((s->m_apistack.alloc_top - s->m_apistack.bottom) * 2 + 5) + extra;
    size_t newBytes = static_cast<size_t>(static_cast<int64_t>(newCount)) * sizeof(HksObject);
    HksObject* newStack = static_cast<HksObject*>(hkbInternal_hks_getMemoryNoHeader(s, newBytes, ALLOC_API_STACK));

    if (s->m_apistack.top + extra <= s->m_apistack.alloc_top) {
        hkbInternal_hks_MemoryManager_release(s->m_global, newStack, newBytes, ALLOC_API_STACK);
        return;
    }

    HksObject* oldBottom = s->m_apistack.bottom;
    int baseOffset = static_cast<int>(s->m_apistack.base - oldBottom);
    int topOffset = static_cast<int>(s->m_apistack.top - oldBottom);
    unsigned int oldBytes = (oldBottom == NULL)
        ? 0
        : static_cast<unsigned int>((static_cast<int>(s->m_apistack.vol_alloc_top - oldBottom) + 5) * sizeof(HksObject));

    memcpy_2(newStack, oldBottom, oldBytes);
    memset_2(reinterpret_cast<char*>(newStack) + oldBytes, 0, newBytes - oldBytes);

    for (ptrdiff_t i = static_cast<int>(m_current - m_records); i > -1; --i) {
        m_records[i].m_base = newStack + (m_records[i].m_base - oldBottom);
    }

    for (UpValue* uv = s->pending; uv != NULL; uv = uv->m_next) {
        uv->m_value = newStack + static_cast<int>(uv->m_value - oldBottom);
    }

    s->m_apistack.bottom = newStack;
    s->m_apistack.alloc_top = newStack + (static_cast<int64_t>(newCount) - 5);
    s->m_apistack.base = newStack + baseOffset;
    s->m_apistack.top = newStack + topOffset;
    hkbInternal_hks_MemoryManager_release(s->m_global, oldBottom, oldBytes, ALLOC_API_STACK);
}

}
}
}   // namespace ns_hkbInternal_hks_CallStack_growApiStack

// @f4 0x141a07880
namespace ns_hkbInternal_hks_CallStack_recoverFromError {
extern void hkbInternal_hks_closePendingUpvalues(uint64_t, uint64_t);

void hkbInternal_hks_CallStack_recoverFromError(int64_t *argument1,uint64_t argument2,int argument3,uint64_t argument4)
{
  hkbInternal_hks_closePendingUpvalues((uint64_t)(argument2), (uint64_t)(argument4));
  argument1[2] = *argument1 + (int64_t)argument3 * 0x18;
  return;
}
}   // namespace ns_hkbInternal_hks_CallStack_recoverFromError

// @f4 0x141a078c0
namespace ns_hkbInternal_hks_CallStack_functionTailCall {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
struct HksClosure;
}
struct HksObject {
  unsigned t;
  union {
    hks::HksClosure *closure;
    size_t bits;
  } v;
};

namespace hks {
struct HksClosure {
  char gcHeader[16];
  void *m_method, *m_env;
  unsigned char m_mayHaveUpvalues;
  enum MethodFlags { Vararg = 2, NeedsArgTable = 4 };
  struct MethodCache {
    unsigned char consts[8], inst[8];
    // The cache starts at an odd offset in the closure.
    unsigned char m_numRegisters[2], m_flags, num_params;
    unsigned short registers() const {
      unsigned short count;
      memcpy(&count, m_numRegisters, sizeof(count));
      return count;
    }
  } m_cache;
};
struct ApiStack {
  HksObject *top, *base, *alloc_top, *bottom;
};
class CallStack {
  struct ActivationRecord {
    HksObject *m_base;
    const hksInstruction *m_returnAddress;
    short m_tailCallDepth, m_numVarargs;
    int m_numExpectedReturns;
  };
  ActivationRecord *m_records, *m_lastrecord, *m_current;
  const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
  int m_hook_level;
  __forceinline HksObject *adjustLuaParams(lua_State *, HksClosure *,
                                           HksObject *, HksObject *);
  void createArgTable(lua_State *, HksClosure *, HksObject *, HksObject *);

public:
  void growApiStack(lua_State *, int);
  void functionTailCall(lua_State *s, HksObject *function, HksObject *arg_end);
};
}
struct lua_State {
  char gcHeader[16];
  void *m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
};
namespace ktl {
template <class T> void krotate(T *, int, int);
}
namespace hks {
__forceinline HksObject *CallStack::adjustLuaParams(lua_State *s,
                                                    HksClosure *closure,
                                                    HksObject *args,
                                                    HksObject *top) {
  int numParams = closure->m_cache.num_params;
  int registers = closure->m_cache.registers();
  ptrdiff_t size = top - args;
  HksObject *required = top + registers + 1;
  if (required > s->m_apistack.alloc_top) {
    ptrdiff_t argsOffset = args - s->m_apistack.bottom;
    ptrdiff_t topOffset = top - s->m_apistack.bottom;
    growApiStack(s, int(required - s->m_apistack.top));
    args = s->m_apistack.bottom + argsOffset;
    top = s->m_apistack.bottom + topOffset;
  }
  HksObject *base = args + 1;
  if (closure->m_cache.m_flags & HksClosure::Vararg) {
    int extra = int(top - numParams - base);
    extra = extra > 0 ? extra : 0;
    if (extra) {
      m_current->m_numVarargs = short(extra);
      ktl::krotate(args, int(size), extra);
      base += extra;
    }
    if (closure->m_cache.m_flags & HksClosure::NeedsArgTable)
      createArgTable(s, closure, base + numParams, args);
    else
      base[numParams].t = 0;
  }
  s->m_apistack.base = base;
  HksObject *last = base + numParams;
  for (; top < last; ++top)
    top->t = 0;
  s->m_apistack.top = base + registers;
  return base;
}
// src: PC_PDB_2019 0x141a078c0
void CallStack::functionTailCall(lua_State *s, HksObject *function,
                                 HksObject *arg_end) {
  ActivationRecord *record = m_current;
  HksClosure *closure = function->v.closure;
  HksObject *base = s->m_apistack.base - record->m_numVarargs;
  ++record->m_tailCallDepth;
  record->m_numVarargs = 0;
  HksObject *args = base - 1;
  HksObject *top = base - 1;
  while (function != arg_end) {
    *top = *function;
    ++function;
    ++top;
  }
  s->m_apistack.base = base;
  adjustLuaParams(s, closure, args, top);
}
}
}
}   // namespace ns_hkbInternal_hks_CallStack_functionTailCall

// @f4 0x141a07a90
namespace ns_hkbInternal_hks_CallStack_getBase {
uint64_t hkbInternal_hks_CallStack_getBase(int64_t *argument1,int64_t argument2,int argument3)
{
  if (argument3 == (int)((*(int64_t *)(argument2 + 0x28) - *(int64_t *)(argument2 + 0x18)) / 0x18)) {
    return *(uint64_t *)(argument2 + 0x50);
  }
  return *(uint64_t *)(*argument1 + ((int64_t)argument3 + 1) * 0x18);
}
}   // namespace ns_hkbInternal_hks_CallStack_getBase

// @f4 0x141a07ae0
namespace ns_hkbInternal_hks_CallStack_getTop {
extern uint64_t hkbInternal_hks_CallStack_getBase(uint64_t, uint64_t, uint32_t);

int64_t hkbInternal_hks_CallStack_getTop(int64_t *argument1,int64_t argument2,int argument3)
{
  int64_t value1;

  if (argument3 == (int)((*(int64_t *)(argument2 + 0x28) - *(int64_t *)(argument2 + 0x18)) / 0x18)) {
    return *(int64_t *)(argument2 + 0x48);
  }
  value1 = hkbInternal_hks_CallStack_getBase((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(argument3 + 1));
  return value1 + ((int64_t)*(short *)(*argument1 + 0x12 + (int64_t)argument3 * 0x18) + 1) * -0x10;
}
}   // namespace ns_hkbInternal_hks_CallStack_getTop

// @f4 0x141a07b60
namespace ns_hkbInternal_hks_CallStack_getFunction {
namespace hkbInternal { namespace hks {

struct lua_State;   // src: PDB 1.10.155
struct HksObject;   // src: PDB 1.10.155

extern "C" HksObject* hkbInternal_hks_CallStack_getBase(void* self, lua_State* state, int level);

// CallStack::getFunction  // src: PDB 1.10.155
HksObject* getFunction(void* self, lua_State* state, int level)
{
    return (HksObject*)((char*)hkbInternal_hks_CallStack_getBase(self, state, level) - 16);
}

} }
}   // namespace ns_hkbInternal_hks_CallStack_getFunction

// @f4 0x141a07b80
namespace ns_hkbInternal_hks_CallStack_isLua {
struct Object;

struct Object
{
    int m0; // +0x0
};

Object* hkbInternal_hks_CallStack_getFunction();

bool hkbInternal_hks_CallStack_isLua()
{
    return ((hkbInternal_hks_CallStack_getFunction()->m0 & 0xf) == 9);
}
}   // namespace ns_hkbInternal_hks_CallStack_isLua

// @f4 0x141a07ba0
namespace ns_hkbInternal_hks_CallStack_getLuaFunction {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

Object* hkbInternal_hks_CallStack_getFunction();

void* hkbInternal_hks_CallStack_getLuaFunction()
{
    return hkbInternal_hks_CallStack_getFunction()->m8;
}
}   // namespace ns_hkbInternal_hks_CallStack_getLuaFunction

// @f4 0x141a07bc0
namespace ns_hkbInternal_hks_CallStack_getTailCallDepth {
struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    int16_t value;
};

struct Container
{
    Object* entries;
};

int hkbInternal_hks_CallStack_getTailCallDepth(Container* self, int index)
{
    return self->entries[index].value;
}
}   // namespace ns_hkbInternal_hks_CallStack_getTailCallDepth

// @f4 0x141a07be0
namespace ns_hkbInternal_hks_CallStack_getPC {
extern uint64_t hkbInternal_hks_CallStack_isLua(uint64_t, uint64_t, uint32_t);
extern uint64_t hkbInternal_hks_CallStack_getLuaFunction(uint64_t, uint64_t, uint32_t);

int64_t hkbInternal_hks_CallStack_getPC(int64_t *argument1,int64_t argument2,int argument3)
{
  int64_t value1;
  char value2;
  int64_t value3;

  value2 = (char)hkbInternal_hks_CallStack_isLua((uint64_t)(argument1), (uint64_t)(argument2), (uint32_t)(argument3));
  if ((value2 != '\0') && (argument3 != -1)) {
    if (argument3 == (int)argument1[5]) {
      return argument1[4];
    }
    if (argument3 == (int)((argument1[2] - *argument1) / 0x18)) {
      return argument1[3];
    }
    value1 = *(int64_t *)(*argument1 + 0x20 + (int64_t)argument3 * 0x18);
    if (value1 != 0) {
      value3 = hkbInternal_hks_CallStack_getLuaFunction((uint64_t)(argument2 + 0x18), (uint64_t)(argument2), (uint32_t)(argument3));
      if (value1 == *(int64_t *)(*(int64_t *)(value3 + 0x10) + 0x20)) {
        return value1;
      }
      return value1 + -4;
    }
  }
  return 0;
}
}   // namespace ns_hkbInternal_hks_CallStack_getPC

// @f4 0x141a07cd0
namespace ns_hkbInternal_hks_CallStack_containsAnyLua {
struct Container
{
    void* begin;
    void* unk08;
    void* end;
};

bool hkbInternal_hks_CallStack_isLua(Container* container, void* item, uint32_t index);

bool hkbInternal_hks_CallStack_containsAnyLua(Container* container, void* item)
{
    int64_t count = ((char*)container->end - (char*)container->begin) / 24;
    int index = (int)count;
    if (index >= 0)
    {
        do
        {
            if (hkbInternal_hks_CallStack_isLua(container, item, (uint32_t)index))
                return true;
            --index;
        } while (index >= 0);
    }
    return false;
}
}   // namespace ns_hkbInternal_hks_CallStack_containsAnyLua

// @f4 0x141a07d50
namespace ns_hkbInternal_hks_UpValue_close {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class GenericChunkHeader
        {
        public:
            GenericChunkHeader* m_next;
            size_t m_flags;
        };

        struct HksGcWeights
        {
            int m_weight0;
            int m_weight1;
            int m_weight2;
            int m_weight3;
            int m_weight4;
            int m_weight5;
            int m_weight6;
            int m_weight7;
            int m_weight8;
            int m_weight9;
            int m_weight10;
            int m_weight11;
        };

        class MemoryManager;

        class GarbageCollector
        {
        public:
            enum Phase
            {
                PHASE_MARK = 1
            };

            void writeBarrier(const GenericChunkHeader* chunk, const HksObject* value);

            int m_target;
            int m_stepsLeft;
            int m_stepLimit;
            HksGcWeights m_costs;
            int m_unit;
            void* m_jumpPoint;
            lua_State* m_mainState;
            lua_State* m_finalizerState;
            MemoryManager* m_memory;
            int m_phase;
        };

        struct HksGlobal
        {
            void* unk00;
            void* unk08;
            void* unk10;
            void* unk18;
            void* unk20;
            void* unk28;
            void* unk30;
            void* unk38;
            void* unk40;
            void* unk48;
            void* unk50;
            GarbageCollector m_collector;
        };

        class UpValue : public GenericChunkHeader
        {
        public:
            void close(lua_State* s);

            HksObject m_storage;
            HksObject* loc;
            UpValue* m_next;
        };
    }

    struct lua_State : public hks::GenericChunkHeader
    {
        hks::HksGlobal* m_global;
    };

    // Closes the upvalue: copies the value it points at into its own storage and points at that.
    // src: PC_PDB_2019 0x141a07d50
    void hks::UpValue::close(lua_State* s)
    {
        m_storage = *loc;
        loc = &m_storage;
        GarbageCollector& gc = s->m_global->m_collector;
        if (gc.m_phase == GarbageCollector::PHASE_MARK)
        {
            gc.writeBarrier(this, &m_storage);
        }
    }
}
}   // namespace ns_hkbInternal_hks_UpValue_close

// @f4 0x141a07d90
namespace ns_hkbInternal_hks_closePendingUpvalues {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t key;
    Node* next;
};

struct Object
{
    uint8_t unk00[0x68];
    Node* head;
};

void hkbInternal_hks_UpValue_close(Node* node, Object* tree);

void hkbInternal_hks_closePendingUpvalues(Object* tree, uint64_t key)
{
    Node* node = tree->head;
    Node* prev = node;
    while (node != 0)
    {
        if (node->key >= key)
        {
            hkbInternal_hks_UpValue_close(node, tree);
            Node* head = tree->head;
            if (node == head)
            {
                prev = head->next;
                tree->head = prev;
            }
            else
            {
                prev->next = node->next;
            }
        }
        else
        {
            prev = node;
        }
        node = node->next;
    }
}
}   // namespace ns_hkbInternal_hks_closePendingUpvalues

// @f4 0x141a07e10
namespace ns_hkbInternal_hks_UserData_Create {
// hkbInternal::hks::UserData::Create  [0x141a07e10, 87 B]


struct lua_State;
struct hkEnvironment;

struct HashTable;

void* hkbInternal_hks_getMemoryNoSweep(lua_State* aplState, unsigned long long auiValue, int aiType);

namespace hkbInternal
{
	namespace hks
	{
		HashTable* GetCurrentCallingEvironment(lua_State* aplState);

		class UserData
		{
		public:
			void* m_pUnk000;        // +0x00
			UserData* m_pNext;      // +0x08
			HashTable* m_pEnv;  // +0x10
			void* m_pUnk018;        // +0x18

			static UserData* Create(lua_State* aplState, unsigned long long auiValue);
		};
	}
}

namespace hkbInternal
{
	namespace hks
	{
		UserData* UserData::Create(lua_State* aplState, unsigned long long auiValue)
		{
			UserData* pData = (UserData*)hkbInternal_hks_getMemoryNoSweep(aplState, auiValue + 0x20, 0x1b);
			pData->m_pUnk018 = 0;
			pData->m_pEnv = GetCurrentCallingEvironment(aplState);
			UserData** ppHead = (UserData**)(*(char**)((char*)aplState + 0x10) + 0x1f8);
			pData->m_pNext = *ppHead;
			*ppHead = pData;
			return pData;
		}
	}
}
}   // namespace ns_hkbInternal_hks_UserData_Create

// @f4 0x141a07e70
namespace ns_hkbInternal_hks_GarbageCollector_processAllCoroutines {
extern void hkbInternal_hks_closePendingUpvalues(uint64_t, uint64_t);
extern void hkbInternal_hks_RemoveLuaPlusReferencesToCoroutine(uint64_t);

void hkbInternal_hks_GarbageCollector_processAllCoroutines(int64_t argument1)
{
  uint8_t *value1;
  int value2;
  uint8_t *value3;

  value3 = (uint8_t *)(*(int64_t *)(argument1 + 0x48) + 0xb0);
  for (value1 = *(uint8_t **)value3; value1 != (uint8_t *)0x0; value1 = *(uint8_t **)(value1 + 0xb0)) {
    if ((*value1 & 1) == 0) {
      hkbInternal_hks_closePendingUpvalues((uint64_t)(value1), (uint64_t)(*(uint64_t *)(value1 + 0x60)));
      hkbInternal_hks_RemoveLuaPlusReferencesToCoroutine((uint64_t)(value1));
      *(uint64_t *)value3 = *(uint64_t *)(value1 + 0xb0);
      value2 = *(int *)(argument1 + 0x18);
    }
    else {
      value2 = *(int *)(argument1 + 0x2c);
      value3 = value1 + 0xb0;
    }
    *(int *)(argument1 + 4) = *(int *)(argument1 + 4) - value2;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_processAllCoroutines

// @f4 0x141a07ef0
namespace ns_hkbInternal_hks_GarbageCollector_cleanWeakTables {
// src: PC_PDB_2019 0x141a07ef0
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct HashTable;
        struct MemoryManager;
        struct cclosure;
    }

    union HksValue
    {
        hks::cclosure* cClosure;
        hks::HashTable* table;
        void* ptr;
        unsigned int native;
        float number;
        int boolean;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    namespace hks
    {
        struct cclosure
        {
            unsigned int m_flags;
        };

        struct HksGcWeights
        {
            int m_removeString;
            int m_finalizeUserdataNoMM;
            int m_finalizeUserdataGcMM;
            int m_cleanCoroutine;
            int m_removeWeak;
            int m_markObject;
            int m_traverseString;
            int m_traverseUserdata;
            int m_traverseCoroutine;
            int m_traverseWeakTable;
            int m_freeChunk;
            int m_sweepTraverse;
        };

        struct WeakStack_Entry
        {
            int m_weakness;
            HashTable* m_table;
        };

        struct GarbageCollector
        {
            struct ResumeStack
            {
                void* m_storage;
                int m_numEntries;
                unsigned int m_numAllocated;
            };

            struct GreyStack
            {
                hkbInternal::HksObject* m_storage;
                unsigned __int64 m_numEntries;
                unsigned __int64 m_numAllocated;
            };

            struct RemarkStack
            {
                HashTable** m_storage;
                unsigned __int64 m_numAllocated;
                unsigned __int64 m_numEntries;
            };

            struct WeakStack
            {
                WeakStack_Entry* m_storage;
                int m_numEntries;
                unsigned int m_numAllocated;
            };

            int m_target;
            int m_stepsLeft;
            int m_stepLimit;
            HksGcWeights m_costs;
            int m_unit;
            void* m_jumpPoint;
            hkbInternal::lua_State* m_mainState;
            hkbInternal::lua_State* m_finalizerState;
            MemoryManager* m_memory;
            int m_phase;
            ResumeStack m_resumeStack;
            GreyStack m_greyStack;
            RemarkStack m_remarkStack;
            WeakStack m_weakStack;

            void Resume();   // keeps the layout visible; not defined here

        private:
            void cleanWeakTables();
        };

        hkbInternal::HksObject* hkbInternal_hks_HashTable_getNext(HashTable* table, hkbInternal::HksObject* value, hkbInternal::HksObject* key);
        void hkbInternal_hks_HashTable_tableInsert(HashTable* table, hkbInternal::lua_State* state, const hkbInternal::HksObject* key, const hkbInternal::HksObject* value);
    }
}

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

// src: reasoned
static inline bool isNilObject(hkbInternal::HksObject object)
{
    return (object.t & 0xF) == 0;
}


// src: PC_PDB_2019 0x141a07ef0
void hkbInternal::hks::GarbageCollector::cleanWeakTables()
{
    hkbInternal::HksObject key;
    hkbInternal::HksObject nilValue = hkbInternal_hks_NilValue;

    for (int i = 0; i < m_weakStack.m_numEntries; ++i)
    {
        WeakStack_Entry& weakTable = m_weakStack.m_storage[i];
        HashTable* table = weakTable.m_table;
        int weakness = weakTable.m_weakness;

        key = hkbInternal_hks_NilValue;

        hkbInternal::HksObject value;
        hkbInternal::HksObject entry = *hkbInternal_hks_HashTable_getNext(table, &value, &key);
        while (!isNilObject(entry))
        {
            unsigned int type = key.t & 0xF;
            if (((type - 5) & 0xFFFFFFF8) == 0 && type != 11 && (weakness & 2) != 0 && (key.v.cClosure->m_flags & 1) == 0)
            {
                hkbInternal_hks_HashTable_tableInsert(table, m_mainState, &key, &nilValue);
                m_stepsLeft -= m_costs.m_removeWeak;
            }

            type = entry.t & 0xF;
            if (((type - 5) & 0xFFFFFFF8) == 0 && type != 11 && (weakness & 1) != 0 && (entry.v.cClosure->m_flags & 1) == 0)
            {
                hkbInternal_hks_HashTable_tableInsert(table, m_mainState, &key, &nilValue);
                m_stepsLeft -= m_costs.m_removeWeak;
            }

            hkbInternal::HksObject next;
            entry = *hkbInternal_hks_HashTable_getNext(table, &next, &key);
        }

        m_stepsLeft -= m_costs.m_traverseWeakTable;
    }

    m_weakStack.m_numEntries = 0;
}
}   // namespace ns_hkbInternal_hks_GarbageCollector_cleanWeakTables

// @f4 0x141a0b300
namespace ns_hkbInternal_hks_obj_getfenv {
namespace hkbInternal {

struct lua_State;

struct HksObject
{
    unsigned int t;         // 0x00
    void* v;                // 0x08
};

struct HksTable
{
    char pad00[0x10];
    void* env0;             // 0x10
    char pad18[0x78 - 0x18];
    void* env1;             // 0x78
};

struct HksClosure
{
    char pad00[0x18];
    void* env;              // 0x18
};

// src: PC_PDB_2019 0x141a0b300
void hks_obj_getfenv(lua_State* s, const HksObject* obj, HksObject* ret)
{
    void* env = 0;
    int type = obj->t & 0xf;
    switch (type)
    {
    case 9:
        env = ((HksClosure*)obj->v)->env;
        break;
    case 10:
        env = ((HksClosure*)obj->v)->env;
        break;
    case 8:
        env = ((HksTable*)obj->v)->env1;
        break;
    case 7:
        env = ((HksTable*)obj->v)->env0;
        break;
    }
    if (env)
    {
        ret->v = env;
        ret->t = 5;
    }
    else
        ret->t = 0;
}

}
}   // namespace ns_hkbInternal_hks_obj_getfenv

// @f4 0x141a0b360
namespace ns_hkbInternal_hks_obj_setfenv {
struct Node {
    uint8_t unk00[0x10];
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20[0x50];
    uint64_t unk70;
    uint64_t unk78;
};

struct Context {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Event {
    uint32_t type;
    uint8_t unk04[4];
    Node* node;
};

struct Payload {
    uint64_t unk00;
    uint64_t unk08;
};

void hkbInternal_hks_GarbageCollector_writeBarrier(void* lock, Node* node);

int hkbInternal_hks_obj_setfenv(Context* context, Event* event, Payload* payload)
{
    uint32_t type = event->type & 0xf;

    if (type == 9) {
        event->node->unk18 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(lock, event->node);
        return 1;
    }
    if (type == 8) {
        Node* node = event->node;
        node->unk70 = payload->unk00;
        node->unk78 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(lock, event->node);
        return 1;
    }
    if (type == 7) {
        Node* node = event->node;
        node->unk10 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(lock, node);
        return 1;
    }
    if (type == 0xa) {
        event->node->unk18 = payload->unk08;
        void* lock = context->unk10 + 0x58;
        if (*(uint32_t*)((uint8_t*)lock + 0x60) == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(lock, event->node);
        return 1;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_obj_setfenv

// @f4 0x141a0b410
namespace ns_hkbInternal_hks_obj_getmetatable {
namespace hkbInternal
{

// src: reasoned names for the object tags and metatable pointer flag
enum HksType
{
    HKS_TNIL = 0,
    HKS_TTABLE = 5,
    HKS_TUSERDATA = 7,
    HKS_TSTRUCT = 12,
    HKS_TYPE_MASK = 15
};

const uint64_t kStructFlag = 1;

// src: reasoned names for the value representations
union HksValue
{
    void* pointer;
    uint64_t bits;
};

// src: PC_PDB_2019 0x141a0b410
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: reasoned names for extracting a type or value from an object
static inline int GetType(HksObject object)
{
    return static_cast<int>(object.t & HKS_TYPE_MASK);
}

static inline void* GetPointer(HksObject object)
{
    return object.v.pointer;
}

namespace hks
{

// src: PC_PDB_2019 0x141a0b410 for the base type
class ChunkHeader
{
    uint64_t unknown00;
    uint64_t unknown08;
};

// src: PC_PDB_2019 0x141a1baa0 for getByString
class HashTable : public ChunkHeader
{
public:
    HksObject getByString(HksObject key) const;
    uint64_t metatable; // src: reasoned name
};

// src: reasoned name for a userdata object's metatable
class UserData : public ChunkHeader
{
    uint64_t unknown10;

public:
    uint64_t metatable;
};

// src: reasoned name for a structure instance's metatable
class StructInst : public ChunkHeader
{
    uint64_t unknown10;
    uint64_t unknown18;

public:
    uint64_t metatable;
};

// src: reasoned names for the registry and its interned type names
struct HksGlobal
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t unknown068;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t unknown080;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t unknown098;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint64_t unknown0b8;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t unknown100;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    uint64_t unknown170;
    uint64_t unknown178;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t unknown198;
    uint64_t unknown1a0;
    uint64_t unknown1a8;
    uint64_t unknown1b0;
    uint64_t unknown1b8;
    uint64_t unknown1c0;
    uint64_t unknown1c8;
    HashTable* metatableRegistry;
    uint64_t unknown1d8;
    uint64_t unknown1e0;
    uint64_t unknown1e8;
    uint64_t unknown1f0;
    uint64_t unknown1f8;
    uint64_t unknown200;
    uint64_t internedNameWords[43 * 2]; // Q14: Stored as pairs of words for the interned-name lookup.
};

}

// src: PC_PDB_2019 0x141a0b410
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

// src: reasoned name for converting an object to a tagged metatable pointer
static inline uint64_t ToMetatable(const HksObject& object)
{
    // Q14: Decode the metatable from the two words of an object.
    struct ObjectWords
    {
        uint64_t tag;
        uint64_t value;
    } words;
    memcpy(&words, &object, sizeof(words));
    unsigned int type = static_cast<unsigned int>(words.tag) & HKS_TYPE_MASK;
    uint64_t metatable = words.value;
    if (type == HKS_TNIL)
        metatable = 0;
    else if (type == HKS_TSTRUCT)
        metatable |= kStructFlag;
    return metatable;
}

// src: PC_PDB_2019 0x141a0b410
int hks_obj_getmetatable(lua_State* s, const HksObject* obj, HksObject* ret)
{
    const int firstTypeName = 27; // src: reasoned name for the type names' starting index
    int type = GetType(*obj);
    uint64_t metatable;

    switch (type)
    {
    case HKS_TTABLE:
        metatable = static_cast<hks::HashTable*>(GetPointer(*obj))->metatable;
        break;
    case HKS_TUSERDATA:
        metatable = static_cast<hks::UserData*>(GetPointer(*obj))->metatable;
        break;
    case HKS_TSTRUCT:
        metatable = static_cast<hks::StructInst*>(GetPointer(*obj))->metatable;
        break;
    default:
    {
        hks::HksGlobal* global = s->m_global;
        const ptrdiff_t nameIndex = static_cast<ptrdiff_t>(type) + firstTypeName;
        const int wordsPerName = 2; // src: size of an interned-name object in words
        HksObject key;
        memcpy(&key, &global->internedNameWords[wordsPerName * nameIndex], sizeof(key));
        metatable = ToMetatable(global->metatableRegistry->getByString(key));
        break;
    }
    }

    if (!metatable)
        return 0;

    if (metatable & kStructFlag)
    {
        ret->t = HKS_TSTRUCT;
        ret->v.bits = metatable & ~kStructFlag;
    }
    else
    {
        ret->t = HKS_TTABLE;
        ret->v.bits = metatable;
    }

    return 1;
}

}
}   // namespace ns_hkbInternal_hks_obj_getmetatable

// @f4 0x141a0b500
namespace ns_hkbInternal_hks_obj_setmetatable {
void hkbInternal_hks_setMetaTable();

int hkbInternal_hks_obj_setmetatable()
{
    hkbInternal_hks_setMetaTable();
    return 0;
}
}   // namespace ns_hkbInternal_hks_obj_setmetatable

// @f4 0x141a0b520
namespace ns_hkbInternal_hks_obj_gettable {
namespace hkbInternal
{
struct lua_State;
struct hksInstruction;

// src: PC_PDB_2019 0x141a0b520
union HksValue
{
    void* ptr;
    uint64_t bits;
    float number;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

enum HksObjectType { TNIL = 0, TTABLE = 5, TSTRUCT = 12 };

namespace hks
{
struct HashTable
{
    HksObject getValue(const HksObject* key) const;
};

class StructInst
{
public:
    HksObject getValue(const HksObject* key) const;
};

HksObject gettable_event_outofline_table(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* pc, unsigned int counter);
HksObject gettable_event_outofline_struct(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* pc, unsigned int counter);
HksObject gettable_event_outofline_other(lua_State* s, HksObject table, const HksObject* key, const hksInstruction* pc, unsigned int counter);
}

inline int ObjectType(HksObject obj) { return obj.t & 0xf; }
inline void* ObjectPointer(HksObject obj) { return obj.v.ptr; }

template <class Container>
inline bool tryGetValue(HksObject& value, HksObject table, const HksObject* key)
{
    const Container* container = static_cast<const Container*>(ObjectPointer(table));
    HksObject found = container->getValue(key);
    if (ObjectType(found) == TNIL)
        return false;
    value = found;
    return true;
}

// src: PC_PDB_2019 0x141a0b520
HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key)
{
    HksObject result;
    const HksObject lookup = table;
    HksObject found;
    return ObjectType(lookup) == TTABLE
        ? (tryGetValue<hks::HashTable>(found, lookup, key)
            ? (result = found)
            : (result = hks::gettable_event_outofline_table(s, lookup, key, 0, 32)))
        : ObjectType(lookup) == TSTRUCT
            ? (tryGetValue<hks::StructInst>(found, lookup, key)
                ? (result = found)
                : (result = hks::gettable_event_outofline_struct(s, lookup, key, 0, 32)))
            : (result = hks::gettable_event_outofline_other(s, lookup, key, 0, 32));
}
}
}   // namespace ns_hkbInternal_hks_obj_gettable

// @f4 0x141a0b680
namespace ns_hkbInternal_hks_obj_getfield {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
}

struct hksInstruction;

// src: PC_PDB_2019 hkbInternal::HksValue
union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

// src: PC_PDB_2019 hkbInternal::HksObject
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: PC_PDB_2019 hkbInternal::HksObjectType (values as the code tests them: the low nibble of HksObject::t)
enum HksObjectType
{
    HKS_NIL = 0x0,
    HKS_TABLE = 0x5,
    HKS_STRUCT = 0xc
};

namespace hks
{

// src: PC_PDB_2019 hkbInternal::hks::HashTable (fields as 0x141a1baa0 reads them)
struct HashTable
{
    unsigned int unk00[7];
    unsigned int m_mask;
    struct HashEntry
    {
        HksObject key;
        HksObject value;
    };
    HashEntry* m_entries;
    HksObject getByString(HksObject key) const;
};

extern const HksObject hkbInternal_hks_NilValue;

// src: reasoned from 0x141a36e80 (hkbInternal::hks pointer hash: folded twice, then masked)
unsigned int hkbInternal_hks_STRING_HASH(unsigned long long mask, const void* pointer)
{
    unsigned long long h = (unsigned long long)pointer;
    h ^= h >> 3;
    h ^= h >> 5;
    return (unsigned int)(h & mask);
}

// The table lookup is carried in this file: the target compiles to the game's bytes only when the compiler can see the
// whole body of this call (hash included), because then it keeps the by-value arguments of the inlined helper in their
// parameter homes after the call. Reconstructed from the function's code; not compared.
// src: PC_PDB_2019 0x141a1baa0
// @f4-second-body 0x141a1baa0
HksObject HashTable::getByString(HksObject key) const
{
    const HashEntry* entries = m_entries;
    if (entries == NULL)
        return hkbInternal_hks_NilValue;
    const unsigned int mask = m_mask;
    const void* pointer = key.v.ptr;
    const unsigned int hash = hkbInternal_hks_STRING_HASH(mask, pointer);
    const unsigned int type = key.t & 0xf;
    const HashEntry* entry = entries + hash;
    while (entry != NULL)
    {
        HksObject entryKey;
        entryKey.t = entry->key.t;
        entryKey.v = entry->key.v;
        if ((entryKey.t & 0xf) == type)
        {
            bool same;
            switch (type)
            {
            case HKS_TABLE:
            case HKS_STRUCT:
                same = entryKey.v.ptr == pointer;
                break;
            case HKS_NIL:
                same = true;
                break;
            default:
                same = entryKey.v.native == key.v.native && entryKey.v.ptr == pointer;
                break;
            }
            if (same)
            {
                HksObject value;
                value.t = entry->value.t;
                value.v = entry->value.v;
                return value;
            }
        }
        // the link to the next entry of the bucket is kept in front of the entry array, one slot per entry
        const unsigned long long index = (unsigned long long)(entry - entries);
        const HashEntry* const* links = (const HashEntry* const*)entries;
        entry = *(links - index - 1);
    }
    return hkbInternal_hks_NilValue;
}

// src: PC_PDB_2019 hkbInternal::hks::StructInst
struct StructInst
{
    // Q14: noalias on the struct lookup: only with it do the key and table copies of the inlined helper share one
    // slot each, as in the game
    __declspec(noalias) HksObject getByString(HksObject key) const;
};

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject table, HksObject key, const hksInstruction* instr, unsigned int loopCount);

// src: reasoned (type tag tests on a copy of the object)
__forceinline bool hksIsTable(HksObject o)
{
    return (o.t & 0xf) == HKS_TABLE;
}

__forceinline bool hksIsStruct(HksObject o)
{
    return (o.t & 0xf) == HKS_STRUCT;
}

// Q14: the container pointer is taken from a copy of the object (the game loads the whole object for it)
__forceinline HashTable* hksTableOf(HksObject o)
{
    return o.v.table;
}

__forceinline StructInst* hksStructOf(HksObject o)
{
    return o.v.tstruct;
}

// src: PC_PDB_2019 0x141a50b40 hkbInternal::hks::gettable_event_string
__forceinline HksObject gettable_event_string(lua_State* s, HksObject table, HksObject key, const hksInstruction* pc, unsigned int count)
{
    if (hksIsTable(table))
    {
        // Q14: the found value's scope ends before the slow path
        {
            HksObject result = hksTableOf(table)->getByString(key);
            if ((result.t & 0xf) != HKS_NIL)
                return result;
        }
        return gettable_event_string_outofline_table(s, table, key, pc, count);
    }
    if (hksIsStruct(table))
    {
        // Q14: the found value's scope ends before the slow path
        {
            HksObject result = hksStructOf(table)->getByString(key);
            if ((result.t & 0xf) != HKS_NIL)
                return result;
        }
        return gettable_event_string_outofline_struct(s, table, key, pc, count);
    }
    return gettable_event_string_outofline_other(s, table, key, pc, count);
}
}

// src: PC_PDB_2019 0x141a0b680
HksObject hks_obj_getfield(lua_State* s, HksObject table, HksObject key)
{
    return hks::gettable_event_string(s, table, key, NULL, 0x20);
}
}
}   // namespace ns_hkbInternal_hks_obj_getfield

// @f4 0x141a0b830
namespace ns_hkbInternal_hks_obj_settable {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hks_obj_settable@hkbInternal@@YAXPEAUlua_State@1@PEBUHksObject@1@11@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		void tableInsert(hkbInternal::lua_State * s, hkbInternal::HksObject const * key, hkbInternal::HksObject const * value);
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		void insert(hkbInternal::lua_State * s, hkbInternal::HksObject const * key, hkbInternal::HksObject const * value);
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	struct Metatable
	{
	};
}}
namespace hkbInternal {
	void hks_obj_settable(hkbInternal::lua_State * s, hkbInternal::HksObject const * tbl, hkbInternal::HksObject const * key, hkbInternal::HksObject const * val);
}
namespace hkbInternal { namespace hks {
	void settable_event_outofline(hkbInternal::lua_State * s, hkbInternal::HksObject table, hkbInternal::HksObject const * key, hkbInternal::HksObject const * value, hkbInternal::hksInstruction const * PC, unsigned int counter);
}}
// ref: Lua 5.1.5 lapi.c lua_settable / luaV_settable fast path (MIT), the base of Havok Script
namespace hkbInternal {
inline unsigned int objType(HksObject o) { return o.t & 0xf; }
inline hks::HashTable* objTable(HksObject o) { return o.v.table; }
inline hks::StructInst* objStruct(HksObject o) { return o.v.tstruct; }
void hks_obj_settable(lua_State* s, const HksObject* tbl, const HksObject* key, const HksObject* value)
{
    if (objType(*tbl) == 5)
    {
        hks::HashTable* h = objTable(*tbl);
        if (!h->m_meta)
        {
            h->tableInsert(s, key, value);
            return;
        }
    }
    else if (objType(*tbl) == 12)
    {
        hks::StructInst* st = objStruct(*tbl);
        if (!st->m_slotStorage[2].ptr)
        {
            st->insert(s, key, value);
            return;
        }
    }
    hks::settable_event_outofline(s, *tbl, key, value, 0, 0x20);
}
}
}   // namespace ns_hkbInternal_hks_obj_settable

// @f4 0x141a0b8c0
namespace ns_hkbInternal_hks_obj_rawget {
namespace hkbInternal {
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
}

struct HksObject {
    unsigned int taggedType;
    union {
        hks::HashTable* table;
        hks::StructInst* structure;
    } value;
};

namespace hks {
struct HashTable {
    HksObject getValue(const HksObject* key) const;
};

struct StructInst {
    HksObject getValue(const HksObject* key) const;
};
}

// src: PC_PDB_2019 0x141a0b8c0
void hks_obj_rawget(lua_State*, const HksObject* object, const HksObject* key, HksObject* result)
{
    if ((object->taggedType & 0xf) == 5) {
        const HksObject value = object->value.table->getValue(key);
        memcpy(result, &value, sizeof(value));
    } else {
        const HksObject value = object->value.structure->getValue(key);
        memcpy(result, &value, sizeof(value));
    }
}

}
}   // namespace ns_hkbInternal_hks_obj_rawget

// @f4 0x141a0b910
namespace ns_hkbInternal_hks_obj_rawgeti {
// src: PC_PDB_2019 0x141a0b910 (symbol map: hkbInternal::hks_obj_rawgeti(lua_State*, HksObject const*, int, HksObject*),
//      hkbInternal::hks::HashTable::getArrayValue(int) const, which returns an HksObject by value; the object the
//      value points to keeps a hash table at +0x28 when it is not a table itself; 0x145b0a498 is the shared nil value)

namespace hkbInternal {

struct lua_State;

enum
{
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5
};

namespace hks {
class HashTable;
}

struct HksObject;

struct HksStructInst
{
    inline HksObject getArrayValue(int index) const;

    uint8_t unk00[0x28];
    hks::HashTable* m_table;   // 28
};

// src: PC_PDB_2019
struct HksObject
{
    unsigned int t;
    union
    {
        void* ptr;
        float number;
        int boolean;
        hks::HashTable* table;
        HksStructInst* structInst;
    } v;
};

namespace hks {

class HashTable
{
public:
    HksObject getArrayValue(int index) const;
};

}  // namespace hks

extern const HksObject hkbInternal_hks_NilValue;   // the shared nil value

// The array value of the struct's backing table, nil when it has none
inline HksObject HksStructInst::getArrayValue(int index) const
{
    if (m_table) {
        return m_table->getArrayValue(index);
    }
    return hkbInternal_hks_NilValue;
}

// src: PC_PDB_2019 0x141a0b910
void hks_obj_rawgeti(lua_State* s, const HksObject* t, int key, HksObject* result)
{
    if ((t->t & 0xf) == TTABLE) {
        HksObject value = t->v.table->getArrayValue(key);   // Q14: named value: the game copies from the stack slot, not through the returned pointer
        *result = value;
    } else {
        *result = t->v.structInst->getArrayValue(key);
    }
}

}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_obj_rawgeti

// @f4 0x141a0b9a0
namespace ns_hkbInternal_hks_obj_rawset {
// src: PC_PDB_2019 0x141a0b9a0
// hkbInternal::hks_obj_rawset: writes value at key into a script table or a
// struct instance, dispatching on the container's type tag.

namespace hkbInternal {

struct lua_State;

enum HksType
{
    HKS_TTABLE = 5
};

enum { HKS_TMASK = 0xf };

union HksValue
{
    void* p;
    bool b;
    double n;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct HashTable
{
    void tableInsert(lua_State* s, HksObject const* key, HksObject const* value);
};

struct StructInst
{
    void insert(lua_State* s, HksObject const* key, HksObject const* value);
};

} // namespace hks

void hks_obj_rawset(lua_State* s, HksObject const* tbl, HksObject const* key, HksObject const* value)
{
    if ((tbl->t & HKS_TMASK) == HKS_TTABLE)
        ((hks::HashTable*)tbl->v.p)->tableInsert(s, key, value);
    else
        ((hks::StructInst*)tbl->v.p)->insert(s, key, value);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_obj_rawset

// @f4 0x141a0b9d0
namespace ns_hkbInternal_hks_obj_rawseti {
struct Arg {
    uint32_t type;
    uint32_t unk04;
    void* object;
};

void* hkbInternal_hks_StructInst_ensureBackTableForArrayInsert(void* object, void* first, uint32_t zero1, uint32_t zero2, uint32_t value);
void* hkbInternal_hks_HashTable_insertInteger(void* result, void* first, uint32_t value, void* fourth);

void* hkbInternal_hks_obj_rawseti(void* first, Arg* arg, uint32_t value, void* fourth)
{
    if ((arg->type & 0xf) == 5)
        return hkbInternal_hks_HashTable_insertInteger(arg->object, first, value, fourth);

    return hkbInternal_hks_HashTable_insertInteger(hkbInternal_hks_StructInst_ensureBackTableForArrayInsert(arg->object, first, 0, 0, value), first, value, fourth);
}
}   // namespace ns_hkbInternal_hks_obj_rawseti

// @f4 0x141a0ba30
namespace ns_hkbInternal_hks_obj_next {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void hkbInternal_hks_StructInst_getNext(void*, void*, void*);
void hkbInternal_hks_HashTable_getNext(void*, void*);

void* hkbInternal_hks_obj_next(void* apArg1, Object* apArg2, Object3* apArg3, Object2* apArg4)
{
    StackObj20 tmp;
    if ((apArg2->m0 & 0xf) == 5)
    {
        hkbInternal_hks_HashTable_getNext(apArg2->m8, &tmp);
    }
    else
    {
        hkbInternal_hks_StructInst_getNext(apArg2->m8, &tmp, apArg3);
    }
    apArg4->m0 = tmp.m0;
    (&apArg4->m8)[0] = tmp.m8;
    if (((*(unsigned char*)&apArg4->m0) & 0xf) == 0)
    {
        apArg3->m0 = 0;
    }
    return tmp.m8;
}
}   // namespace ns_hkbInternal_hks_obj_next

// @f4 0x141a0ba90
namespace ns_hkbInternal_hks_obj_objlen {
// Stand-in types: only the members this function touches.
namespace hkbInternal
{
    namespace hks
    {
        struct HashTable
        {
            unsigned int contiguousArraySize() const;
        };

        struct InternString
        {
            size_t m_flags;
            int m_length;
        };

        struct UserData
        {
            size_t m_sizeBits;   // chunk header: size in bits 10 and up, header included
        };

        struct StructInst
        {
            char pad0[0x28];
            HashTable* m_hashTable;
        };
    }

    struct HksObject
    {
        unsigned int t;
        union
        {
            float number;
            hks::InternString* str;
            hks::HashTable* table;
            hks::UserData* userData;
            hks::StructInst* structInst;
        } v;
    };

    struct lua_State;

    int hkss_stringPrint(char* buffer, size_t size, const char* format, ...);

    // src: PC_PDB_2019 0x141a0ba90
    // The length operator without metamethods: string length, array part of a table or struct, userdata size, and
    // for numbers the length of their printed form.
    unsigned __int64 hks_obj_objlen(lua_State* s, const HksObject* obj)
    {
        int type = obj->t & 0xf;
        switch (type)
        {
        case 3:
            {
                char buffer[256];
                return hkss_stringPrint(buffer, 256, "%0.8g", obj->v.number);
            }
        case 4:
            return obj->v.str->m_length;
        case 5:
            return obj->v.table->contiguousArraySize();
        case 7:
            return (obj->v.userData->m_sizeBits >> 10) - 0x20;
        case 12:
            {
                hks::HashTable* table = obj->v.structInst->m_hashTable;
                return table ? table->contiguousArraySize() : 0;
            }
        default:
            return 0;
        }
    }
}
}   // namespace ns_hkbInternal_hks_obj_objlen

// @f4 0x141a0bb60
namespace ns_hkbInternal_hks_obj_gc_write_barrier {
struct Inner
{
    char pad00[0x60];
    int unk60;
};

struct Outer
{
    char pad00[0x10];
    char* unk10;
};

void hkbInternal_hks_GarbageCollector_writeBarrier(void* arg);

void hkbInternal_hks_obj_gc_write_barrier(Outer* outer)
{
    Inner* inner = (Inner*)(outer->unk10 + 0x58);
    if (inner->unk60 == 1)
        hkbInternal_hks_GarbageCollector_writeBarrier(inner);
}
}   // namespace ns_hkbInternal_hks_obj_gc_write_barrier

// @f4 0x141a0bb80
namespace ns_hkbInternal_hks_obj_rawgetslot_outofline {
// src: PC_PDB_2019 0x141a0bb80

namespace hkbInternal
{
enum HksObjectType
{
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12
};

namespace hks
{
class InternString;
class StructInst;
class StructProto;
class StructSlot;
class HksGlobal;
struct UpValue;
struct CallSite;

class ChunkHeader
{
public:
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

class StructSlot
{
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};

class StructProto
{
public:
    const StructSlot* findSlot(InternString* name) const
    {
        for (unsigned __int64 i = 0; i < m_slotsSize; ++i)
        {
            if (m_slots[i].m_name == name)
                return &m_slots[i];
        }
        return 0;
    }

    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};
} // namespace hks

union HksValue
{
    void* ptr;
    unsigned int native;
    int boolean;
    float number;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{
class StructInst : public ChunkHeader
{
public:
    const StructProto* getProto() const
    {
        return static_cast<const StructProto*>(m_slotStorage[1].ptr);
    }

    unsigned int getSlotType(unsigned __int64 position) const
    {
        return reinterpret_cast<const unsigned char*>(&m_slotStorage[position & ~7ull])[position & 7] & 0xf;
    }

    HksValue m_slotStorage[2];
};

struct CallStack
{
    void* m_records;
    void* m_lastrecord;
    void* m_current;
    unsigned int m_current_lua_pc;
    void* m_current_c_closure;
    void* m_current_lua_closure;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
} // namespace hks

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

inline void pushObject(lua_State* s, const HksObject& obj)
{
    // Q14: keep the redundant s->m_apistack.top read before updating top so
    // the register allocator assigns proto to r11 and s to rbx.
    HksObject* top = s->m_apistack.top;
    *s->m_apistack.top = obj;
    s->m_apistack.top = top + 1;
}

inline void pushNil(lua_State* s)
{
    // Q14: keep the redundant s->m_apistack.top read before updating top so
    // the register allocator assigns proto to r11 and s to rbx.
    HksObject* top = s->m_apistack.top;
    s->m_apistack.top->t = TNIL;
    s->m_apistack.top = top + 1;
}

inline HksObject slotValue(const hks::StructInst* instance, const hks::StructSlot* slot)
{
    // Q14: read slot->m_slotPosIndex directly in both expressions so the slot
    // value stays in rdx instead of r8.
    HksObject value;
    value.t = instance->getSlotType(slot->m_slotPosIndex);
    value.v = instance->m_slotStorage[slot->m_slotPosIndex];
    return value;
}

// src: PC_PDB_2019 0x141a0bb80
void hks_obj_rawgetslot_outofline(lua_State* s, const hks::StructInst* st, hks::InternString* iname)
{
    const hks::StructSlot* slot = st->getProto()->findSlot(iname);
    if (!slot)
    {
        pushNil(s);
        return;
    }
    pushObject(s, slotValue(st, slot));
}
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_obj_rawgetslot_outofline

// @f4 0x141a0bc30
namespace ns_hkbInternal_hks_obj_rawsetslot_outofline {
namespace hkbInternal {
struct lua_State;
namespace hks {
class InternString;
class StructInst;
class StructProto;
class GenericChunkHeader {
public:
    unsigned __int64 m_flags;
};
class ChunkHeader : public GenericChunkHeader {
public:
    ChunkHeader* m_next;
};
}
union HksValue {
    hks::StructInst* structure;
    hks::StructProto* proto;
    unsigned char tags[8];
};
struct HksObject {
    unsigned int t;
    HksValue v;
};
namespace hks {
class StructSlot {
public:
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex, m_slotPosIndex;
};
class StructProto {
public:
    size_t m_slotsSize;
    int m_hasMeta, m_hasBacking, m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];

    const StructSlot* findSlot(InternString* name) const {
        for (size_t i = 0; i < m_slotsSize; ++i) {
            if (m_slots[i].m_name == name)
                return &m_slots[i];
        }
        return 0;
    }
};
class StructInst : public ChunkHeader {
public:
    // The allocation appends slot groups after the two header slots.
    HksValue m_slotStorage[2];
    StructProto* proto() const { return m_slotStorage[1].proto; }
    void set(const StructSlot* slot, const HksObject* value) {
        const unsigned int pos = slot->m_slotPosIndex;
        m_slotStorage[pos & ~size_t(7)].tags[pos % 8] = value->t & 15;
        m_slotStorage[slot->m_slotPosIndex] = value->v;
    }
};
class GarbageCollector {
public:
    unsigned char collectorData[0x60];
    int m_phase;
    void writeBarrier(const GenericChunkHeader*, const HksObject*);
};
struct HksGlobal {
    unsigned char memoryManager[0x58];
    GarbageCollector m_collector;
};
namespace StructUtil {
void throwTypeError(lua_State*, const StructSlot*, const HksObject*, const char*, ...);
}
}
struct lua_State {
    hks::ChunkHeader m_header;
    hks::HksGlobal* m_global;
    unsigned char callStack[0x30];
    struct ApiStack { HksObject* top; HksObject* base; HksObject* allocTop; HksObject* bottom; } m_apistack;
};
extern const char string_1809[47]; // Error text for assignment to a missing slot.
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
int hksi_lua_error(lua_State*);

// src: PC_PDB_2019 0x141a0bc30
void hks_obj_rawsetslot_outofline(lua_State* s, hks::StructInst* st, hks::InternString* iname)
{
    const hks::StructSlot* slot = st->proto()->findSlot(iname);
    if (!slot) {
        hksi_lua_pushlstring(s, string_1809, sizeof(string_1809) - 1);
        hksi_lua_error(s);
        return;
    }

    const HksObject* top = s->m_apistack.top;
    const HksObject* value = top - 1;
    unsigned int type = top[-1].t & 15;
    if (type && slot->m_type &&
        (type != slot->m_type ||
         (slot->m_type == 12 && value->v.structure->proto()->m_protoIndex != slot->m_protoIndex))) {
        hks::StructUtil::throwTypeError(s, slot, value, "Assignment check in hks_rawsetslot failed:");
    }
    st->set(slot, value);
    hks::GarbageCollector& gc = s->m_global->m_collector;
    if (gc.m_phase == 1)
        gc.writeBarrier(st, value);
}
}
}   // namespace ns_hkbInternal_hks_obj_rawsetslot_outofline

// @f4 0x141a0bd80
namespace ns_hkbInternal_hks_obj_rawget_array {
// src: PC_PDB_2019 0x141a0bd80
// hkbInternal::hks_obj_rawget_array (Havok Script runtime)
namespace hkbInternal {

struct lua_State;

struct HksObject {
    unsigned long long t;
    void* ptr;
};

namespace hks {

struct HashTable {
    HksObject getValueFromArrayPart(int index);
    HksObject getArrayValue(int index) const;

    unsigned long long unk00;
};

}

struct HksUserData {
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hks::HashTable* metatable;
};

extern unsigned long long hkbInternal_hks_NilValue;
extern unsigned long long hkbInternal_hks_NilValue_v_cClosure;

HksObject hks_obj_rawget_array(lua_State* s, const HksObject* objectToGet, int arrayIndex)
{
    if ((static_cast<unsigned int>(objectToGet->t) & 0xf) == 5)
        return static_cast<hks::HashTable*>(objectToGet->ptr)->getValueFromArrayPart(arrayIndex);
    hks::HashTable* table = static_cast<HksUserData*>(objectToGet->ptr)->metatable;
    HksObject value;
    if (table) {
        HksObject found = table->getArrayValue(arrayIndex);
        void*& hi = value.ptr;
        unsigned long long& lo = value.t;
        hi = found.ptr;
        lo = found.t;
    } else {
        void*& hi = value.ptr;
        unsigned long long& lo = value.t;
        hi = reinterpret_cast<void*>(hkbInternal_hks_NilValue_v_cClosure);
        lo = hkbInternal_hks_NilValue;
    }
    return value;
}

}
}   // namespace ns_hkbInternal_hks_obj_rawget_array

// @f4 0x141a0be20
namespace ns_hkbInternal_hks_obj_rawset_array {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

void hkbInternal_hks_HashTable_insertInteger(void*, void*, int, void*);
void hkbInternal_hks_HashTable_insertValueIntoArrayPart(void*, void*, int, void*);
void* hkbInternal_hks_StructInst_ensureBackTableForArrayInsert(void*, void*, int, int, int);

void hkbInternal_hks_obj_rawset_array(void* apArg1, Object* apArg2, int apArg3, void* apArg4)
{
    if ((apArg2->m0 & 0xf) == 5)
    {
        hkbInternal_hks_HashTable_insertValueIntoArrayPart(apArg2->m8, apArg1, apArg3, apArg4);
        return;
    }
    void* result = hkbInternal_hks_StructInst_ensureBackTableForArrayInsert(apArg2->m8, apArg1, 0, 0, apArg3);
    hkbInternal_hks_HashTable_insertInteger(result, apArg1, apArg3, apArg4);
}
}   // namespace ns_hkbInternal_hks_obj_rawset_array

// @f4 0x141a0bea0
namespace ns_hkbInternal_hks_obj_rawlength {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    namespace hks
    {
        class HashTable
        {
        public:
            unsigned int contiguousArraySize() const;
        };
    }

    struct lua_State;

    struct HksObject
    {
        uint32_t type;
        uint8_t unknown004[0x4];
        void* object;
    };

    struct ArrayData
    {
        uint8_t unknown000[0x28];
        hks::HashTable* table;
        uint32_t length;
    };

    unsigned __int64 hks_obj_rawlength(lua_State* state, const HksObject* object);
}

unsigned __int64 hkbInternal::hks_obj_rawlength(hkbInternal::lua_State* state, const hkbInternal::HksObject* object)
{
    uint32_t kind = object->type & 0xf;
    if (kind == 5)
    {
        const ArrayData* data = (const ArrayData*)object->object;
        return data->length;
    }
    if (kind == 0xc)
    {
        const ArrayData* data = (const ArrayData*)object->object;
        hks::HashTable* table = data->table;
        return table != NULL ? table->contiguousArraySize() : 0;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_obj_rawlength

// @f4 0x141a0bf00
namespace ns_hkbInternal_hks_obj_markUsedForReffing {
namespace hkbInternal {
struct lua_State { };
struct HksObject { uint32_t type; uint32_t unk04; void* field08; };
int hks_obj_markUsedForReffing(lua_State* s, const HksObject* tableObject);
}
extern "C" int hkbInternal_hks_HashTable_prepareForReffing(void* obj, hkbInternal::lua_State* s);

// src: PC_PDB_2019 0x141a0bf00
int hkbInternal::hks_obj_markUsedForReffing(lua_State* s, const HksObject* tableObject)
{
    if ((tableObject->type & 0xf) == 5) goto case5;
    void* table = tableObject->field08;
    void* target = *(void**)((char*)table + 0x28);
    return hkbInternal_hks_HashTable_prepareForReffing(target, s);
case5:
    return hkbInternal_hks_HashTable_prepareForReffing(tableObject->field08, s);
}
}   // namespace ns_hkbInternal_hks_obj_markUsedForReffing

// @f4 0x141a0bf30
namespace ns_hkbInternal_hks_cclosure_Create {
namespace hkbInternal {

struct HksObject
{
    unsigned __int64 value;
    unsigned __int64 type;
};

struct lua_State;

namespace hks {

struct HashTable;
struct InternString;

enum AllocTypes { ALLOC_CCLOSURE = 3 };

void* getMemoryNoSweep(lua_State* s, unsigned __int64 size, AllocTypes type);
HashTable* GetCurrentCallingEvironment(lua_State* s);

struct ChunkHeader
{
    char pad[16];
};

}

struct lua_State : hks::ChunkHeader
{
    void* m_global;                 // 0x10
    char m_callStack[0x30];         // 0x18
    HksObject* top;                 // 0x48
};

namespace hks {

struct cclosure : ChunkHeader
{
    int (*m_function)(lua_State*);  // 0x10
    HashTable* m_env;               // 0x18
    short m_numUpvalues;            // 0x20
    short m_flags;                  // 0x22
    InternString* m_name;           // 0x28
    HksObject m_upvalues[1];        // 0x30

    static cclosure* Create(lua_State* s, int (*function)(lua_State*), int num_upvalues, int internal, int profilerTreatClosureAsFunc);
};

// src: PC_PDB_2019 0x141a0bf30
cclosure* cclosure::Create(lua_State* s, int (*function)(lua_State*), int num_upvalues, int internal, int profilerTreatClosureAsFunc)
{
    cclosure* c = (cclosure*)getMemoryNoSweep(s, ((__int64)num_upvalues + 3) * sizeof(HksObject), ALLOC_CCLOSURE);
    c->m_function = function;
    c->m_env = GetCurrentCallingEvironment(s);
    c->m_numUpvalues = (short)num_upvalues;
    c->m_flags = 0;
    if (internal)
        c->m_flags = 1;
    if (profilerTreatClosureAsFunc)
        c->m_flags |= 4;
    HksObject* src = s->top - (__int64)num_upvalues;
    for (int i = 0; i < num_upvalues; ++i)
        c->m_upvalues[i] = src[i];
    c->m_name = 0;
    return c;
}

}
}
}   // namespace ns_hkbInternal_hks_cclosure_Create

// @f4 0x141a10000
namespace ns_hkbInternal_luaL_optinteger {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal {
    int luaL_optinteger(hkbInternal::lua_State*, int, int);
}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a51ee0
    int hksi_lua_isnone(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a51e00
    int hksi_lua_isnil(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a0f620
    int luaL_checkinteger(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a10000 (function name)
// src: PDB 1.10.155 (parameter names)
int hkbInternal::luaL_optinteger(hkbInternal::lua_State* s, int narg, int d)
{
    int value;

    value = hkbInternal::hksi_lua_isnone(s, narg);
    if (value == 0)
    {
        value = hkbInternal::hksi_lua_isnil(s, narg);
        if (value == 0)
        {
            value = hkbInternal::luaL_checkinteger(s, narg);
            return value;
        }
    }
    return d;
}
}   // namespace ns_hkbInternal_luaL_optinteger

// @f4 0x141a10060
namespace ns_hkbInternal_luaL_optlstring {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_luaL_optlstring(lua_State* s, int narg, const char* d, size_t* len);

    // src: PC_PDB_2019 0x141a10060
    const char* luaL_optlstring(lua_State* s, int narg, const char* d, size_t* len)
    {
        return hksi_luaL_optlstring(s, narg, d, len);
    }
}
}   // namespace ns_hkbInternal_luaL_optlstring

// @f4 0x141a10070
namespace ns_hkbInternal_hksi_luaL_optlstring {
namespace hkbInternal
{
struct lua_State;
int hksi_lua_isnone(lua_State* s, int idx);
int hksi_lua_isnil(lua_State* s, int idx);
const char* hksi_luaL_checklstring(lua_State* s, int narg, unsigned __int64* l);

// src: PC_PDB_2019 0x141a10070
const char* hksi_luaL_optlstring(lua_State* s, int narg, const char* d, unsigned __int64* l)
{
    if (hksi_lua_isnone(s, narg) || hksi_lua_isnil(s, narg))
    {
        if (l && d)
            *l = strlen(d);
        return d;
    }
    return hksi_luaL_checklstring(s, narg, l);
}
}
}   // namespace ns_hkbInternal_hksi_luaL_optlstring

// @f4 0x141a100f0
namespace ns_hkbInternal_luaL_optnumber {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal {
    float luaL_optnumber(hkbInternal::lua_State*, int, float);
}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a51ee0
    int hksi_lua_isnone(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a51e00
    int hksi_lua_isnil(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a0f6e0
    float luaL_checknumber(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a100f0 (function name)
// src: PDB 1.10.155 (parameter names)
float hkbInternal::luaL_optnumber(hkbInternal::lua_State* s, int narg, float d)
{
    int value;
    float amount;

    value = hkbInternal::hksi_lua_isnone(s, narg);
    if (value == 0)
    {
        value = hkbInternal::hksi_lua_isnil(s, narg);
        if (value == 0)
        {
            amount = hkbInternal::luaL_checknumber(s, narg);
            return amount;
        }
    }
    return d;
}
}   // namespace ns_hkbInternal_luaL_optnumber

// @f4 0x141a10150
namespace ns_hkbInternal_luaL_prepbuffer {
void hkbInternal_hksi_luaL_prepbuffer();

void hkbInternal_luaL_prepbuffer(void)
{
    hkbInternal_hksi_luaL_prepbuffer();
    return;
}
}   // namespace ns_hkbInternal_luaL_prepbuffer

// @f4 0x141a10160
namespace ns_hkbInternal_hksi_luaL_prepbuffer {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

void hkbInternal_hksi_bufferToStack(Object*);

void* hkbInternal_hksi_luaL_prepbuffer(Object* apArg1)
{
    if (apArg1->m0 != &apArg1->m18)
    {
        hkbInternal_hksi_bufferToStack(apArg1);
    }
    return &apArg1->m18;
}
}   // namespace ns_hkbInternal_hksi_luaL_prepbuffer

// @f4 0x141a10190
namespace ns_hkbInternal_luaL_pushresult {
void hkbInternal_hksi_luaL_pushresult();

void hkbInternal_luaL_pushresult(void)
{
    hkbInternal_hksi_luaL_pushresult();
    return;
}
}   // namespace ns_hkbInternal_luaL_pushresult

// @f4 0x141a101a0
namespace ns_hkbInternal_hksi_luaL_pushresult {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void hkbInternal_hksi_lua_concat(void*, int);
void hkbInternal_hksi_bufferToStack(void*);

void hkbInternal_hksi_luaL_pushresult(Object* apArg1)
{
    hkbInternal_hksi_bufferToStack(apArg1);
    hkbInternal_hksi_lua_concat(apArg1->m10, apArg1->m8);
}
}   // namespace ns_hkbInternal_hksi_luaL_pushresult

// @f4 0x141a101d0
namespace ns_hkbInternal_luaL_ref {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_ref(lua_State* s, int t);

    // src: PC_PDB_2019 0x141a101d0
    int luaL_ref(lua_State* s, int t)
    {
        return hksi_luaL_ref(s, t);
    }
}
}   // namespace ns_hkbInternal_luaL_ref

// @f4 0x141a101e0
namespace ns_hkbInternal_hksi_luaL_ref {
// Havok Script (hks) auxiliary library: luaL_ref, as Lua 5.1's lauxlib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
        };
    };

    struct HksGlobal
    {
        uint8_t pad0000[0x1c8];
        HksObject m_registry;   // 0x1c8
    };

    struct HksClosure
    {
        uint8_t pad0000[0x18];
        void* m_env;            // 0x18
        uint8_t pad0020[0x10];
        HksObject m_upvals[1];  // 0x30
    };

    struct lua_State
    {
        uint8_t pad0000[0x10];
        HksGlobal* m_global;    // 0x10
        uint8_t pad0018[0x30];
        HksObject* m_top;       // 0x48
        HksObject* m_base;      // 0x50
        uint8_t pad0058[0x18];
        HksObject m_globals;    // 0x70
        HksObject m_env;        // 0x80
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TLIGHTUSERDATA = 2,
        LUA_TTABLE = 5,
        LUA_REGISTRYINDEX = -10000,
        LUA_ENVIRONINDEX = -10001,
        LUA_GLOBALSINDEX = -10002,
        LUA_REFNIL = -1,
        FREELIST_REF = 2
    };

    HksObject hks_obj_rawget_array(lua_State* L, const HksObject* t, int n);
    int hks_obj_markUsedForReffing(lua_State* L, const HksObject* t);
    size_t hksi_lua_rawlength(lua_State* L, int idx);
    void* hksi_lua_rawget_array_lud(lua_State* L, int idx, int n);
    void hksi_lua_rawset_array_lud(lua_State* L, int idx, int n, void* p);
    void hksi_lua_rawset_array(lua_State* L, int idx, int n);

    __forceinline HksObject* hks_index2adr(lua_State* L, int idx)
    {
        if (idx > LUA_REGISTRYINDEX)
        {
            if (idx > 0)
                return (L->m_base - 1) + idx;
            return L->m_top + idx;
        }
        if (idx == LUA_REGISTRYINDEX)
            return &L->m_global->m_registry;
        if (idx == LUA_GLOBALSINDEX)
            return &L->m_globals;
        if (idx == LUA_ENVIRONINDEX)
        {
            void* env = ((HksClosure*)L->m_base[-1].v)->m_env;
            L->m_env.t = LUA_TTABLE;
            L->m_env.v = env;
            return &L->m_env;
        }
        return &((HksClosure*)L->m_base[-1].v)->m_upvals[LUA_GLOBALSINDEX - 1 - idx];
    }

    __forceinline int hks_obj_type(HksObject o) { return o.t & 0xf; }
    __forceinline uint32_t hks_obj_lightuserdata(HksObject o) { return (uint32_t)(uintptr_t)o.v; }

    __forceinline unsigned hks_refvalue(lua_State* L, const HksObject* table, HksObject freelist)
    {
        if (hks_obj_type(freelist) == LUA_TLIGHTUSERDATA)
            return hks_obj_lightuserdata(freelist);
        return hks_obj_markUsedForReffing(L, table);
    }

    // src: PC_PDB_2019 0x141a101e0
    int hksi_luaL_ref(lua_State* L, int t)
    {
        HksObject* o = L->m_top - 1;
        if (o >= L->m_base && (o->t & 0xf) == LUA_TNIL)
        {
            L->m_top = o;   // remove from stack
            return LUA_REFNIL;   // 'nil' has a unique fixed reference
        }
        const HksObject* table = hks_index2adr(L, t);
        int ref = hks_refvalue(L, table, hks_obj_rawget_array(L, table, FREELIST_REF));
        if (ref == 0)   // no free elements
            ref = (int)hksi_lua_rawlength(L, t);   // create new reference
        else
        {
            if (t > LUA_REGISTRYINDEX && t <= 0)
                t = (int)(L->m_top - L->m_base) + t + 1;
            void* next = hksi_lua_rawget_array_lud(L, t, ref + 1);
            hksi_lua_rawset_array_lud(L, t, FREELIST_REF, next);   // (t)[FREELIST_REF] = t[ref]
        }
        hksi_lua_rawset_array(L, t, ref + 1);
        return ref + 1;
    }
}
}   // namespace ns_hkbInternal_hksi_luaL_ref

// @f4 0x141a10360
namespace ns_hkbInternal_luaI_openlib {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct lua_State;
struct luaL_Reg;

void hkbInternal_hksI_openlib(lua_State* state, const char* libraryName, const luaL_Reg* library, int nup, int upvalueCount);

void luaI_openlib(lua_State* state, const char* libraryName, const luaL_Reg* library, int nup)
{
    int upvalueCount = 0;
    hkbInternal_hksI_openlib(state, libraryName, library, nup, upvalueCount);
}

}
}   // namespace ns_hkbInternal_luaI_openlib

// @f4 0x141a10380
namespace ns_hkbInternal_luaL_register {
// src: PC_PDB_2019 0x141a10380

void hkbInternal_hksI_openlib(void* L, const char* libname, const void* funcs, int unknown4, int unknown5);

void luaL_register(void* L, const char* libname, const void* funcs)
{
    hkbInternal_hksI_openlib(L, libname, funcs, 0, 0);
}
}   // namespace ns_hkbInternal_luaL_register

// @f4 0x141a103b0
namespace ns_hkbInternal_hksi_luaL_typename {
extern void hkbInternal_hksi_lua_typename(uint64_t, uint64_t);
extern uint64_t hkbInternal_hksi_lua_type(void);

void hkbInternal_hksi_luaL_typename(uint64_t argument1)
{
  uint32_t value1;

  value1 = (uint32_t)hkbInternal_hksi_lua_type();
  hkbInternal_hksi_lua_typename((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkbInternal_hksi_luaL_typename

// @f4 0x141a103e0
namespace ns_hkbInternal_luaL_typerror {
void hkbInternal_hksi_luaL_typerror();

void hkbInternal_luaL_typerror(void)
{
    hkbInternal_hksi_luaL_typerror();
    return;
}
}   // namespace ns_hkbInternal_luaL_typerror

// @f4 0x141a103f0
namespace ns_hkbInternal_hksi_luaL_typerror {
extern uint64_t hkbInternal_hksi_lua_pushfstring(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hksi_luaL_argerror(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbInternal_hksi_luaL_typename(void);

void hkbInternal_hksi_luaL_typerror(uint64_t argument1,uint32_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = hkbInternal_hksi_luaL_typename();
  value1 = hkbInternal_hksi_lua_pushfstring((uint64_t)(argument1), (uint64_t)("%s expected, got %s"), (uint64_t)(argument3), (uint64_t)(value1));
  hkbInternal_hksi_luaL_argerror((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkbInternal_hksi_luaL_typerror

// @f4 0x141a10450
namespace ns_hkbInternal_luaL_unref {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_unref(lua_State* s, int t, int ref);

    // src: PC_PDB_2019 0x141a10450
    void luaL_unref(lua_State* s, int t, int ref)
    {
        hksi_luaL_unref(s, t, ref);
    }
}
}   // namespace ns_hkbInternal_luaL_unref

// @f4 0x141a10460
namespace ns_hkbInternal_hksi_luaL_unref {
struct Container
{
    uint8_t unk00[0x48];
    uint64_t end;
    uint64_t begin;
};

void* hkbInternal_hksi_lua_rawget_array_lud(Container* container, int index, int mode);
void hkbInternal_hksi_lua_rawset_array_lud(Container* container, int index, int mode, int64_t value);

void hkbInternal_hksi_luaL_unref(Container* container, int index, int count)
{
    if (count < 0)
        return;

    int slot = index;
    if ((uint32_t)(index + 9999) <= 9999)
    {
        slot = index + 1;
        slot += (int)((int64_t)(container->end - container->begin) >> 4);
    }

    void* element = hkbInternal_hksi_lua_rawget_array_lud(container, slot, 2);
    hkbInternal_hksi_lua_rawset_array_lud(container, slot, count, (int64_t)element);
    hkbInternal_hksi_lua_rawset_array_lud(container, slot, 2, (int64_t)(count - 1));
}
}   // namespace ns_hkbInternal_hksi_luaL_unref

// @f4 0x141a104f0
namespace ns_hkbInternal_luaL_where {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_where(lua_State* s, int lvl);

    // src: PC_PDB_2019 0x141a104f0
    void luaL_where(lua_State* s, int lvl)
    {
        hksi_luaL_where(s, lvl);
    }
}
}   // namespace ns_hkbInternal_luaL_where

// @f4 0x141a10500
namespace ns_hkbInternal_hksi_luaL_where {
namespace hkbInternal {

struct lua_State;

struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int nparams;
    int flags;
    int linedefined;
    int lastlinedefined;
    char short_src[512];
    int i_ci;
    int tailcalls;
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);
const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

// src: PC_PDB_2019 0x141a10500
void hksi_luaL_where(lua_State* s, int lvl)
{
    lua_Debug ar;
    if (hksi_lua_getstack(s, lvl, &ar)) {
        hksi_lua_getinfo(s, "Sl", &ar);
        if (ar.currentline > 0) {
            hksi_lua_pushfstring(s, "%s:%d: ", ar.short_src, ar.currentline);
            return;
        }
    }
    hksi_lua_pushlstring(s, "", 0);
}

}
}   // namespace ns_hkbInternal_hksi_luaL_where

// @f4 0x141a10580
namespace ns_hkbInternal_hks_traceback {
void hkbInternal_hksi_hks_traceback();

void hkbInternal_hks_traceback(void)
{
    hkbInternal_hksi_hks_traceback();
    return;
}
}   // namespace ns_hkbInternal_hks_traceback

// @f4 0x141a10590
namespace ns_hkbInternal_hksi_hks_traceback {
// src: PC_PDB_2019 0x141a10590
namespace hkbInternal {
struct lua_State;

struct HksObject {
  long long type;
  long long value;
};

namespace hks {
struct HksGlobal;
struct CallSite;
struct UpValue;
struct InternString;

struct CallStack {
  void* base;
  void* top;
  void* last;
  void* current;
  void* extra;
  void* reserved;
  void growApiStack(lua_State* state, int count);
};

struct ApiStack {
  HksObject* top;
  HksObject* bottom;
  HksObject* last;
  void* reserved;
};
}  // namespace hks

struct lua_Debug {
  int event;
  const char* name;
  const char* namewhat;
  const char* what;
  const char* source;
  int currentline;
  int nups;
  int nparams;
  int isvararg;
  int linedefined;
  int lastlinedefined;
  char short_src[512];
  int i_ci;
};

struct lua_State {
  char header[16];
  hks::HksGlobal* m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
  hks::UpValue* pending;
  HksObject globals;
  HksObject m_cEnv;
  hks::CallSite* m_callsites;
  int m_numberOfCCalls;
  void* m_context;
  hks::InternString* m_name;
  lua_State* m_next;
  lua_State* m_nextStateStack;
  int m_status;
  int m_error;
};

void hksi_lua_pushlstring(lua_State* state, const char* str, unsigned long long len);
int hksi_lua_getstack(lua_State* state, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* state, const char* what, lua_Debug* ar);
const char* hksi_lua_pushfstring(lua_State* state, const char* fmt, ...);
void hksi_lua_concat(lua_State* state, int count);

void hksi_hks_traceback(lua_State* targetstate, lua_State* tracedstate, int startlvl, int maxlevels) {
  lua_Debug ar;
  int status = tracedstate->m_status;
  int code = status > 0 ? (status > 2 ? (status != 3 ? (status == 4 ? tracedstate->m_error : 0) : -2) : 0) : 0;
  if (startlvl < 0 || (code != -2 && code != 0 && code != -100)) {
    hksi_lua_pushlstring(targetstate, "stack traceback:\n", 0x11);
    return;
  }
  int base = (int)(targetstate->m_apistack.top - targetstate->m_apistack.bottom);
  if (targetstate->m_apistack.top + 4 > targetstate->m_apistack.last)
    targetstate->m_callStack.growApiStack(targetstate, 4);
  hksi_lua_pushlstring(targetstate, "stack traceback:", 16);
  for (int level = startlvl; level < maxlevels; level++) {
    if (!hksi_lua_getstack(tracedstate, level, &ar))
      break;
    if (!hksi_lua_getinfo(tracedstate, "nSl", &ar))
      break;
    hksi_lua_pushfstring(targetstate, "\n\t%s:", ar.short_src);
    if (ar.currentline > 0)
      hksi_lua_pushfstring(targetstate, "%d:", ar.currentline);
    if (ar.name && *ar.name)
      hksi_lua_pushfstring(targetstate, " in function '%s'", ar.name);
    else {
      switch (*ar.what) {
        case 'C':
        case 't':
          hksi_lua_pushlstring(targetstate, " ?", 2);
          break;
        case 'm':
          hksi_lua_pushlstring(targetstate, " in main chunk", 14);
          break;
        default:
          hksi_lua_pushfstring(targetstate, " in function <%s:%d>", ar.short_src, ar.linedefined);
          break;
      }
    }
    hksi_lua_concat(targetstate, (int)(targetstate->m_apistack.top - targetstate->m_apistack.bottom) - base);
  }
}
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_traceback

// @f4 0x141a10790
namespace ns_hkbInternal_hksL_loadbuffer {
void hkbInternal_hksi_hksL_loadbuffer();

void hkbInternal_hksL_loadbuffer(void)
{
    hkbInternal_hksi_hksL_loadbuffer();
    return;
}
}   // namespace ns_hkbInternal_hksL_loadbuffer

// @f4 0x141a107a0
namespace ns_hkbInternal_hksi_hksL_loadbuffer {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_hksL_loadbuffer@hkbInternal@@YAHPEAUlua_State@1@AEBUHksCompilerSettings@1@PEBD_K2@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal {
	int hksi_hks_load(hkbInternal::lua_State * s, hkbInternal::HksCompilerSettings const & options, char const * (__cdecl*)(hkbInternal::lua_State *,void *,unsigned __int64 *), void * readerData, char const * chunkName);
}
// ref: Lua 5.1.5 lauxlib.c luaL_loadbuffer (MIT), the base of Havok Script
namespace hkbInternal {
const char* bufferReader(lua_State* s, void* ud, unsigned __int64* size);
static void cleanFileName(const char* src, char* dst)
{
    char* start = dst;
    char* slash = dst;
    while (*src != '\0')
    {
        char c = *src++;
        if (c == '\\')
        {
            c = '/';
        }
        if (c == '/' && dst > start && dst[-1] == '/')
        {
            continue;
        }
        if (c == '.' && (dst == start || dst[-1] == '/'))
        {
            char next = *src;
            if (next == '/' || next == '\\' || next == '\0')
            {
                if (next != '\0')
                {
                    ++src;
                }
                continue;
            }
            if (next == '.' && (src[1] == '/' || src[1] == '\\' || src[1] == '\0'))
            {
                if (src[1] != '\0')
                {
                    src += 2;
                }
                else
                {
                    ++src;
                }
                if (slash > start)
                {
                    dst = slash;
                    while (dst > start && dst[-1] != '/')
                    {
                        --dst;
                    }
                    slash = dst;
                }
                continue;
            }
        }
        if (c == '/')
        {
            slash = dst;
        }
        *dst++ = c;
    }
    *dst = '\0';
}
struct LoadBufferData { const char* buff; unsigned __int64 sz; };
int hkbInternal_hksi_hksL_loadbuffer(lua_State* s, const HksCompilerSettings& options, const char* buff, unsigned __int64 sz, const char* name)
{
    LoadBufferData readerData;
    readerData.buff = buff;
    readerData.sz = sz;
    char cleanedFilename[259];
    const char* chunkName = name;
    char* dst = cleanedFilename;
    if (name != buff && strlen(name) < 259)
    {
        if (*name != '=' && *name != '@')
        {
            cleanedFilename[0] = '@';
            dst = cleanedFilename + 1;
        }
        cleanFileName(name, dst);
        chunkName = cleanedFilename;
    }
    return hksi_hks_load(s, options, bufferReader, &readerData, chunkName);
}
}
}   // namespace ns_hkbInternal_hksi_hksL_loadbuffer

// @f4 0x141a10830
namespace ns_hkbInternal_hksL_loadnamedstring {
extern uint8_t string_1847[];
extern void hkbInternal_hkss_stringPrint(uint64_t, uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hksL_loadbuffer(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hksL_loadnamedstring(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  uint8_t buffer118 [272];

  hkbInternal_hkss_stringPrint((uint64_t)(buffer118), (uint64_t)(0x104), (uint64_t)(string_1847), (uint64_t)(argument5));
  hkbInternal_hksL_loadbuffer((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(buffer118));
  return;
}
}   // namespace ns_hkbInternal_hksL_loadnamedstring

// @f4 0x141a108c0
namespace ns_hkbInternal_hksi_hksL_loadstring {
namespace hkbInternal {
struct lua_State { };
struct HksCompilerSettings { };

extern "C" int hkbInternal_hksi_hksL_loadbuffer(lua_State* s, const HksCompilerSettings& options,
                             const char* str, size_t len, const char* chunkName);

// Reads the string as a byte sequence through a field that starts one byte
// into the wrapper, then loads it with the same name used for the chunk.
// src: PC_PDB_2019 0x141a108c0
int hksi_hksL_loadstring(lua_State* s, const HksCompilerSettings& options,
                         const char* str)
{
    struct Bytes {
        char prefix;
        char data[1];
    };
    const Bytes* bytes = (const Bytes*)(str - 1);
    size_t n = (size_t)-1;
    do { ++n; } while (bytes->data[n] != 0);
    return hkbInternal_hksi_hksL_loadbuffer(s, options, str, n, str);
}
}
}   // namespace ns_hkbInternal_hksi_hksL_loadstring

// @f4 0x141a108f0
namespace ns_hkbInternal_hksL_loadfile {
// Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    struct HksFile;
    struct HksCompilerSettings;

    namespace hks
    {
        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };
    }

    struct lua_State
    {
        char pad0[0x48];
        hks::ApiStack m_apistack;
    };

    typedef void* (*lua_Alloc)(void* ud, void* ptr, unsigned __int64 osize, unsigned __int64 nsize);
    typedef const char* (*lua_Reader)(lua_State* s, void* data, unsigned __int64* size);

    // Reader state handed to the chunk loader.
    struct FileReaderData
    {
        int offset;
        HksFile* file;
        char buffer[0x800];
    };

    HksFile* hksf_fopen(const char* filename, const char* mode, lua_Alloc allocator, void* allocatorUD);
    int hksf_fclose(HksFile* file, bool freeFile);
    int return_file_error(lua_State* s, const char* filename);
    void cleanFileName(const char* filename, char* cleaned);
    const char* lua_pushfstring(lua_State* s, const char* fmt, ...);
    void lua_remove(lua_State* s, int index);
}

hkbInternal::lua_Alloc hkbInternal_lua_getallocf(hkbInternal::lua_State* s, void** ud);
int hkbInternal_getSourceOffset(hkbInternal::HksFile* file);
const char* hkbInternal_fileReader(hkbInternal::lua_State* s, void* data, unsigned __int64* size);
int hkbInternal_hks_load(hkbInternal::lua_State* s, const hkbInternal::HksCompilerSettings& options, hkbInternal::lua_Reader reader, void* data, const char* chunkname);
extern const char string_1845[];
extern const char string_1846[];

namespace hkbInternal
{
    // src: PC_PDB_2019 0x141a108f0
    // Opens a script file, loads it as a chunk named "@<cleaned name>" and closes it again.
    int hksL_loadfile(lua_State* s, const HksCompilerSettings& options, const char* filename)
    {
        void* allocatorUD;
        lua_Alloc allocator = hkbInternal_lua_getallocf(s, &allocatorUD);
        HksFile* file = hksf_fopen(filename, string_1845, allocator, allocatorUD);
        if (!file)
            return return_file_error(s, filename);

        char cleanedFilename[0x110];
        cleanFileName(filename, cleanedFilename);
        const char* chunkname = lua_pushfstring(s, string_1846, cleanedFilename);
        int top = (int)(s->m_apistack.top - s->m_apistack.base);

        FileReaderData fileReaderData;
        fileReaderData.file = file;
        fileReaderData.offset = hkbInternal_getSourceOffset(file);
        int result = hkbInternal_hks_load(s, options, hkbInternal_fileReader, &fileReaderData, chunkname);
        lua_remove(s, top);
        hksf_fclose(file, true);
        return result;
    }
}
}   // namespace ns_hkbInternal_hksL_loadfile

// @f4 0x141a109f0
namespace ns_hkbInternal_hksL_checktable {
void hkbInternal_hksi_hksL_checktable();

void hkbInternal_hksL_checktable(void)
{
    hkbInternal_hksi_hksL_checktable();
    return;
}
}   // namespace ns_hkbInternal_hksL_checktable

// @f4 0x141a10a00
namespace ns_hkbInternal_hksi_hksL_checktable {
void hkbInternal_hksi_luaL_typerror(void*, int, const char*);
int hkbInternal_hksi_lua_type(void*, int);

void hkbInternal_hksi_hksL_checktable(void* apArg1, int apArg2)
{
    if (hkbInternal_hksi_lua_type(apArg1, apArg2) != 5)
    {
        if (hkbInternal_hksi_lua_type(apArg1, apArg2) != 0xc)
        {
            hkbInternal_hksi_luaL_typerror(apArg1, apArg2, "table/struct");
        }
    }
}
}   // namespace ns_hkbInternal_hksi_hksL_checktable

// @f4 0x141a10a50
namespace ns_hkbInternal_hksL_totable {
// Havok Script (hks) auxiliary library: hksL_totable, replaces the table (or struct) on top of the stack
// by a plain-table copy of it, keeping its metatable.
namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* L, int extra);
        };

        struct HashPart
        {
            uint8_t pad0000[0x1c];
            unsigned int m_hashMask;   // 0x1c
            uint8_t pad0020[0x10];
            int m_arraySize;           // 0x30
        };

        struct TableHeader
        {
            uint8_t pad0000[0x18];
            int* m_size;          // 0x18
            void* m_sentinel;     // 0x20
            HashPart* m_extra;    // 0x28
        };
    }

    struct lua_State
    {
        uint8_t pad0000[0x18];
        hks::CallStack m_callStack;   // 0x18
        uint8_t pad0019[0x2f];
        HksObject* m_top;             // 0x48
        HksObject* m_base;            // 0x50
        HksObject* m_stackEnd;        // 0x58
    };

    enum
    {
        LUA_TNIL = 0,
        HKS_TTABLE_OR_STRUCT = 12
    };

    void luaL_checktype(lua_State* L, int narg, int t);   // luaL_checktype
    void lua_createtable(lua_State* L, int narr, int nrec);
    int hksi_lua_next(lua_State* L, int idx);
    void hksi_lua_rawset(lua_State* L, int idx);
    int hksi_lua_getmetatable(lua_State* L, int idx);
    int hksi_lua_setmetatable(lua_State* L, int idx);

    __forceinline int hksi_lua_gettop(lua_State* L)
    {
        return (int)(L->m_top - L->m_base);
    }

    __forceinline void hksi_lua_pushvalue(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }

    __forceinline void hksi_lua_pushnil(lua_State* L)
    {
        HksObject* top = L->m_top;
        top++->t = LUA_TNIL;
        L->m_top = top;
    }

    __forceinline void hksi_lua_remove(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        if (idx > 0)
            idx = idx - (int)(top - L->m_base) - 1;   // as an index from the top
        ptrdiff_t n = idx;
        if (idx < 0)
        {
            HksObject* p = top + n;
            __movsq((unsigned __int64*)p, (unsigned __int64*)(p + 1), ((size_t)(-n) << 4) >> 3);
        }
        L->m_top = top - 1;
    }

    // src: PC_PDB_2019 0x141a10a50
    void hksL_totable(lua_State* L)
    {
        if (L->m_top + 5 > L->m_stackEnd)
            L->m_callStack.growApiStack(L, 5);
        luaL_checktype(L, -1, HKS_TTABLE_OR_STRUCT);
        int t = hksi_lua_gettop(L);
        const hks::TableHeader* h = (const hks::TableHeader*)L->m_top[-1].v;
        int narr = 0;
        int nrec = *h->m_size;
        if (h->m_sentinel != 0)
            --nrec;
        if (const hks::HashPart* extra = h->m_extra)
        {
            nrec += ((extra->m_hashMask + 1) >> 1) - 1;
            narr = extra->m_arraySize;
        }
        lua_createtable(L, narr, nrec);
        int copy = hksi_lua_gettop(L);
        hksi_lua_pushnil(L);
        while (hksi_lua_next(L, t))
        {
            hksi_lua_pushvalue(L, -2);
            hksi_lua_pushvalue(L, -2);
            hksi_lua_rawset(L, copy);
            L->m_top -= 1;
        }
        if (hksi_lua_getmetatable(L, t))
            hksi_lua_setmetatable(L, copy);
        hksi_lua_remove(L, t);
    }
}
}   // namespace ns_hkbInternal_hksL_totable

// @f4 0x141a10be0
namespace ns_hkbInternal_hksL_register {
void hkbInternal_hksI_openlib(void* apState, const char* apLibName, const void* apRegs, int aiFlag, int aiIsHksFunc);

// src: PC_PDB_2019 0x141a10be0
void hkbInternal_hksL_register(void* apState, const char* apLibName, const void* apRegs, int aiIsHksFunc)
{
    hkbInternal_hksI_openlib(apState, apLibName, apRegs, 0, aiIsHksFunc);
}
}   // namespace ns_hkbInternal_hksL_register

// @f4 0x141a10c00
namespace ns_hkbInternal_hksL_tostring {
extern const char string_182[];
extern const char string_183[];
extern const char string_258[];
extern const unsigned char string_1694[3];
extern const char string_1849[];
extern const char string_1850[];

namespace hkbInternal
{
    struct HksObject;
    struct lua_State;
    struct lua_Debug;

    namespace hks
    {
        struct HksGlobal;
        struct UpValue;
        struct CallSite;
        struct InternString;

        struct CallStack
        {
            unsigned __int64 unknown_00;
            unsigned __int64 unknown_08;
            unsigned __int64 unknown_10;
            unsigned __int64 unknown_18;
            unsigned __int64 unknown_20;
            unsigned __int64 unknown_28;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        struct DebugHook
        {
            void (*m_callback)(lua_State*, lua_Debug*);
            int m_mask;
            int m_count;
            int m_counter;
            bool m_inuse;
            const void* m_prevPC;
        };
    }

    union HksValue
    {
        void* ptr;
        float number;
        unsigned int native;
        int boolean;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State
    {
        unsigned __int64 unknown_00;
        unsigned __int64 unknown_08;
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
        hks::UpValue* pending;
        HksObject globals;
        HksObject m_cEnv;
        hks::CallSite* m_callsites;
        int m_numberOfCCalls;
        int unknown_9c;
        void* m_context;
        hks::InternString* m_name;
        lua_State* m_next;
        lua_State* m_nextStateStack;
        int m_status;
        int m_error;
        hks::DebugHook m_debugHook;
    };

    void hksL_tostring(lua_State* s, int index);
    int hksi_lua_type(lua_State* s, int index);
    HksObject hks_obj_newlstringhashed(lua_State* s, const char* text, unsigned __int64 length, unsigned int hash);
    void hksi_lua_pushlstring(lua_State* s, const char* text, unsigned __int64 length);
    void hksi_lua_pushvalue(lua_State* s, int index);
    int hksi_lua_toboolean(lua_State* s, int index);
    const void* hksi_lua_topointer(lua_State* s, int index);
    const char* hks_obj_tolstring(lua_State* s, HksObject* value, unsigned __int64* length);
    const char* lua_typename(lua_State* s, int type);
    const char* lua_pushfstring(lua_State* s, const char* format, ...);

    __forceinline void push_lstring_hashed(lua_State* s, const char* str, unsigned __int64 len, unsigned int hash)
    {
        HksObject val = hks_obj_newlstringhashed(s, str, len, hash);
        HksObject* top = s->m_apistack.top;
        *top = val;
        s->m_apistack.top = top + 1;
    }
}

void hkbInternal::hksL_tostring(hkbInternal::lua_State* s, int index) // src: PC_PDB_2019 0x141a10c00
{
    using namespace hkbInternal;
    int type = hksi_lua_type(s, index);
    switch (type)
    {
    case -1:
        push_lstring_hashed(s, string_258, 4, 0x8D0E7465u);
        return;
    case 0:
    {
        const unsigned char* k = string_1694;
        unsigned int len = 3;
        unsigned int a = 0x6B6F7268u;
        unsigned int b = 0x6B6F7268u;
        unsigned int c = 0x6B6F7268u;
        switch (len)
        {
        case 3: a += static_cast<unsigned int>(k[2]) << 8;
        case 2: a += static_cast<unsigned int>(k[1]) << 16;
        case 1: a += static_cast<unsigned int>(k[0]) << 24;
        }
        c ^= b; c -= _rotl(b, 14);
        a ^= c; a -= _rotl(c, 11);
        b ^= a; b -= _rotr(a, 7);
        c ^= b; c -= _rotl(b, 16);
        a ^= c; a -= _rotl(c, 4);
        b ^= a; b -= _rotl(a, 14);
        c ^= b; c -= _rotr(b, 8);
        push_lstring_hashed(s, reinterpret_cast<const char*>(string_1694), 3, c);
        return;
    }
    case 1:
    {
        unsigned __int64 length;
        const char* text = hksi_lua_toboolean(s, index) ? string_183 : string_182;
        if (text == nullptr)
        {
            HksObject* top = s->m_apistack.top;
            top->t = 0;
            s->m_apistack.top = top + 1;
            return;
        }
        length = strlen(text);
        hksi_lua_pushlstring(s, text, length);
        return;
    }
    case 3:
        hksi_lua_pushvalue(s, index);
        {
            HksObject* top = s->m_apistack.top - 1;
            if (top >= s->m_apistack.base)
            {
                hks_obj_tolstring(s, top, nullptr);
            }
        }
        return;
    case 4:
        hksi_lua_pushvalue(s, index);
        return;
    case 11:
        lua_pushfstring(s, string_1849, 0, 0);
        return;
    default:
    {
        const void* value = hksi_lua_topointer(s, index);
        const char* typeName = lua_typename(s, type);
        lua_pushfstring(s, string_1850, typeName, value);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        return;
    }
    }
}
}   // namespace ns_hkbInternal_hksL_tostring

// @f4 0x141a10e60
namespace ns_hkbInternal_hks_Breakpoint_Create {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?Create@Breakpoint@hks@hkbInternal@@SAPEAV123@PEAVDebugger@23@PEBDH@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	class Breakpoint;
}}
namespace hkbInternal { namespace hks {
	class BreakpointList;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class Debugger;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class Breakpoint
	{
	public:
		enum bpStates {};
		enum expressionTypes {};
		static hkbInternal::hks::Breakpoint * Create(hkbInternal::hks::Debugger * parent, char const * file, int line);
		char m_file[512];
		char m_expression[512];
		hkbInternal::hks::Breakpoint* m_next;
		hkbInternal::hks::Breakpoint* m_nextInChain;
		hkbInternal::lua_State* m_coroutine;
		int m_targetHitCount;
		int m_hitCount;
		int m_line;
		int m_refCount;
		hkbInternal::hks::Breakpoint::bpStates m_bpState;
		hkbInternal::hks::Breakpoint::expressionTypes m_hitCountExpression;
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
	class BreakpointList
	{
	public:
		hkbInternal::hks::Breakpoint* m_list[128];
		hkbInternal::hks::Debugger* m_parent;
		hkbInternal::hks::Breakpoint* m_first;
	};
}}
namespace hkbInternal { namespace hks {
	class Debugger
	{
	public:
		enum RunMode {};
		virtual ~Debugger();
		void * Allocate(void * ptr, unsigned __int64 oSize, unsigned __int64 nSize);
		const hkbInternal::hksInstruction* m_entryPC;
		hkbInternal::hks::Debugger::RunMode m_runMode;
		int m_targetCallstackLevel;
		hkbInternal::lua_State* m_targetState;
		int m_stackLevelLineNumTracking[64];
		void* m_allocatorFunction;
		void* m_allocatorUserData;
		unsigned __int64 m_allocated;
		hkbInternal::hks::BreakpointList m_breakpoints;
		hkbInternal::hks::DebugInstance* m_head;
		hkbInternal::lua_State* m_profilerState;
		unsigned __int64 m_lastTime;
		int m_ToggleProfile;
	};
}}
namespace hkbInternal {
	void hkss_stringCopy(char * destination, unsigned __int64 destinationSize, char const * source);
}
namespace hkbInternal { namespace hks {
Breakpoint* Breakpoint::Create(Debugger* parent, const char* file, int line)
{
    Breakpoint* bp = (Breakpoint*)parent->Allocate(0, 0, sizeof(Breakpoint));
    hkss_stringCopy(bp->m_file, 512, file);
    bp->m_expression[0] = 0;
    bp->m_next = 0;
    bp->m_nextInChain = 0;
    bp->m_coroutine = 0;
    bp->m_targetHitCount = 0;
    bp->m_hitCount = 0;
    bp->m_line = line;
    bp->m_refCount = 0;
    bp->m_bpState = (bpStates)0;
    bp->m_hitCountExpression = (expressionTypes)2;
    return bp;
}
}}
}   // namespace ns_hkbInternal_hks_Breakpoint_Create

// @f4 0x141a10ef0
namespace ns_hkbInternal_hks_Breakpoint_Destroy {
void hkbInternal_hks_Debugger_Allocate(void*, void*, int, int);

void hkbInternal_hks_Breakpoint_Destroy(void* apArg1, void* apArg2)
{
    hkbInternal_hks_Debugger_Allocate(apArg2, apArg1, 0x430, 0);
}
}   // namespace ns_hkbInternal_hks_Breakpoint_Destroy

// @f4 0x141a10f80
namespace ns_hkbInternal_hks_Breakpoint_containedInMethod {
extern uint64_t hkbInternal_hks_Breakpoint_SameFileAs(uint64_t, uint64_t);

uint64_t hkbInternal_hks_Breakpoint_containedInMethod(int64_t argument1,int64_t argument2)
{
  int value1;
  int64_t value2;
  char value3;
  int *value4;
  uint32_t value5;

  value2 = *(int64_t *)(argument2 + 0x48);
  value1 = *(int *)(argument1 + 0x420);
  if (value2 != 0) {
    value3 = (char)hkbInternal_hks_Breakpoint_SameFileAs((uint64_t)(argument1), (uint64_t)(*(int64_t *)(value2 + 0x28) + 0x14));
    if (value3 != '\0') {
      value5 = 0;
      if (*(uint32_t *)(value2 + 8) != 0) {
        value4 = *(int **)(value2 + 0x10);
        do {
          if (*value4 == value1) {
            return 1;
          }
          value5 = value5 + 1;
          value4 = value4 + 1;
        } while (value5 < *(uint32_t *)(value2 + 8));
      }
    }
  }
  return 0;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_containedInMethod

// @f4 0x141a10ff0
namespace ns_hkbInternal_hks_BreakpointList_Init {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
namespace hks {

class Debugger;
class Breakpoint;

class BreakpointList
{
public:
    Breakpoint* m_list[128];
    Debugger* m_parent;
    Breakpoint* m_first;

    void Init(Debugger* parent);
};

}
}

void hkbInternal::hks::BreakpointList::Init(Debugger* parent)
{
    for (uint32_t index = 0; index < 128; ++index)
        m_list[index] = nullptr;
    m_parent = parent;
    m_first = nullptr;
}
}   // namespace ns_hkbInternal_hks_BreakpointList_Init

// @f4 0x141a1e050
namespace ns_hkbInternal_hks_endianSwap {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;

struct Object
{
    unsigned char m0; // +0x0
    unsigned char m1; // +0x1
    unsigned char m2; // +0x2
    unsigned char m3; // +0x3
    unsigned char m4; // +0x4
    unsigned char m5; // +0x5
    unsigned char m6; // +0x6
    unsigned char m7; // +0x7
};


// src: PC_PDB_2019 0x141a1e050
namespace hkbInternal {
namespace hks {
void endianSwap(Object* x, void* size)
{
    if ((unsigned __int64)size != 2)
    {
        if ((unsigned __int64)size != 4)
        {
            if ((unsigned __int64)size != 8)
            {
                return;
            }
            int value = x->m0;
            x->m0 = x->m7;
            int value2 = x->m6;
            x->m7 = value;
            int value3 = x->m1;
            x->m1 = value2;
            int value4 = x->m5;
            x->m6 = value3;
            int value5 = x->m2;
            x->m2 = value4;
            int value6 = x->m4;
            x->m5 = value5;
            int value7 = x->m3;
            x->m3 = value6;
            x->m4 = value7;
            return;
        }
        int value8 = x->m0;
        x->m0 = x->m3;
        int value9 = x->m2;
        x->m3 = value8;
        int value10 = x->m1;
        x->m1 = value9;
        x->m2 = value10;
        return;
    }
    int value11 = x->m0;
    x->m0 = x->m1;
    x->m1 = value11;
}
}
}
}   // namespace ns_hkbInternal_hks_endianSwap

// @f4 0x141a1e0e0
namespace ns_hkbInternal_hks_endianSwap_int {
extern void hkbInternal_hks_endianSwap(uint64_t, uint64_t);

uint32_t hkbInternal_hks_endianSwap_int(uint32_t argument1)
{

  hkbInternal_hks_endianSwap((uint64_t)(&argument1), (uint64_t)(4));
  return argument1;
}
}   // namespace ns_hkbInternal_hks_endianSwap_int

// @f4 0x141a1e110
namespace ns_hkbInternal_hks_endianSwap_unsigned_int64 {
extern void hkbInternal_hks_endianSwap(uint64_t, uint64_t);

uint64_t hkbInternal_hks_endianSwap_unsigned_int64(uint64_t argument1)
{

  hkbInternal_hks_endianSwap((uint64_t)(&argument1), (uint64_t)(8));
  return argument1;
}
}   // namespace ns_hkbInternal_hks_endianSwap_unsigned_int64

// @f4 0x141a1e140
namespace ns_hkbInternal_hks_endianSwap_float {
void hkbInternal_hks_endianSwap(void* out, int type);

float hkbInternal_hks_endianSwap_float(float value)
{
    hkbInternal_hks_endianSwap(&value, 4);
    return value;
}
}   // namespace ns_hkbInternal_hks_endianSwap_float

// @f4 0x141a1e170
namespace ns_hkbInternal_hks_HeapAssertions_run {
// src: PC_PDB_2019 0x141a1e170 (declaration types; members are read and written at byte offsets)

extern uint8_t hkbInternal_hks_Visitor_vftable[];
extern uint8_t hkbInternal_hks_ReachableChunksAreValid_vftable[];
void hkbInternal_hks_Visitor_reset(uint8_t*);
void hkbInternal_hks_Visitor_visit(uint8_t*, uint8_t*);

void hkbInternal_hks_HeapAssertions_run(uint8_t* self)
{
    uint64_t l28[4];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
        if (((int32_t)*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x590) > 0)) {
            *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x594) = (((uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x594))[0] + 1);
            if ((*(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x594) == *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x590))) {
                t2 = *(uint64_t*)(self);
                *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
                *(uint64_t*)((uint8_t*)l28) = (uint64_t)hkbInternal_hks_ReachableChunksAreValid_vftable;
                *(uint64_t*)((uint8_t*)l28 + 0x10) = t2;
                hkbInternal_hks_Visitor_visit(((uint8_t*)l28), (uint8_t*)t2);
                *(uint64_t*)((uint8_t*)l28) = (uint64_t)hkbInternal_hks_Visitor_vftable;
                *(uint32_t*)((uint8_t*)(uint8_t*)t1 + 0x594) = 0;
                hkbInternal_hks_Visitor_reset(((uint8_t*)l28));
            }
        }
        v0 = t1;
    } else {
        v0 = (uint64_t)0;
    }
}
}   // namespace ns_hkbInternal_hks_HeapAssertions_run

// @f4 0x141a1e200
namespace ns_hkbInternal_hks_HeapAssertions_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkbInternal_hks_HeapAssertions_run(Object*, void*);

void* hkbInternal_hks_HeapAssertions_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m0 = apArg2;
    hkbInternal_hks_HeapAssertions_run(apArg1, apArg2);
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_HeapAssertions_ctor

// @f4 0x141a1e230
namespace ns_hkbInternal_hks_specialize_instruction_sequence {
namespace hkbInternal
{
union HksValue {
    void* ptr;
    float number;
};
struct HksObject
{
    unsigned t;
    HksValue v;
};
namespace hks
{
enum AllocTypes
{
    instructionProperties = 34
};
class MemoryManager
{
  public:
    void release(void*, size_t, AllocTypes);
};
struct HksGlobal
{
    MemoryManager m_memory;
};

struct GenericChunkHeader
{
    size_t m_flags;
};
struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* m_next;
};
}
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};
namespace hks
{
enum Opcode
{
    HKS_OPCODE_GETFIELD = 0,
    HKS_OPCODE_CALL_I = 2,
    HKS_OPCODE_GETTABLE_S = 10,
    HKS_OPCODE_GETTABLE = 12,
    HKS_OPCODE_SETFIELD = 15,
    HKS_OPCODE_SETTABLE_S = 16,
    HKS_OPCODE_SETTABLE = 20,
    HKS_OPCODE_SETTABLE_BK = 21,
    HKS_OPCODE_TAILCALL_I = 22,
    HKS_OPCODE_CALL = 30,
    HKS_OPCODE_TAILCALL = 37,
    HKS_OPCODE_DATA = 76,
    HKS_OPCODE_MAX = 92
};
struct OpcodeInfo
{
    int opcode;
    int operandModes[5];
    const char* name;
    int writesResult;
    int inputMode;
    int specializedOpcode;
};
extern OpcodeInfo hkbInternal_hks_s_opcodeDesc[];
extern unsigned SET_INSN_OPCODE(unsigned op, unsigned newOpcode);
extern void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

// @f4-second-body 0x141a32290
static void hkbInternal_hks_identifyLeaders(int numInstructions, const unsigned* instructions, unsigned* iProperties)
{
    for (int i = 0; i < numInstructions; ++i)
        iProperties[i] = 0;
    for (int i = 0; i < numInstructions; ++i)
    {
        switch (static_cast<unsigned char>(instructions[i] >> 25) & 127)
        {
        case 13:
            if ((instructions[i] >> 8) & 255)
            {
                iProperties[i + 1] = 1;
                iProperties[i + 2] = 1;
            }
            break;
        case 1: case 4: case 5: case 14:
        case 56: case 57: case 58: case 59: case 61:
            iProperties[i + 1] = 1;
            iProperties[i + 2] = 1;
            break;
        case 28: case 62: case 63:
        {
            iProperties[i + 1] = 1;
            int jump = (instructions[i] >> 8) & 0x1ffff;
            int target = int(ptrdiff_t(i) + jump + 1 - 65535);
            iProperties[target] = 1;
            break;
        }
        }
    }
}

inline unsigned char opcode(unsigned word)
{
    return static_cast<unsigned char>((word >> 25) & 127);
}
inline unsigned char operandA(unsigned word)
{
    return static_cast<unsigned char>(word);
}
inline int operandB(unsigned word)
{
    return (word >> 17) & 511;
}
inline int operandC(unsigned word)
{
    return (word >> 8) & 511;
}
inline bool stringConstant(const HksObject* consts, int operand)
{
    return operand >= 256 && (consts[operand & 255].t & 15) == 4;
}

// src: PC_PDB_2019 0x141a1e230
void specialize_instruction_sequence(lua_State* s, HksObject* consts, unsigned* instructions,
                                     int numInstructions)
{
    for (unsigned i = 0; int(i) < numInstructions; ++i)
    {
        unsigned& instruction = instructions[i];
        unsigned word = instruction;
        if (opcode(word) == HKS_OPCODE_GETTABLE)
        {
            unsigned c = operandC(word);
            if (stringConstant(consts, c))
                instruction = word = (static_cast<unsigned short>(instruction) & 255u) |
                                     (unsigned(size_t(c) << 8) & 0xff00u) | (word & 0x1fe0000u) |
                                     (unsigned(HKS_OPCODE_GETFIELD) << 25);
            else
                instruction = word = SET_INSN_OPCODE(word, HKS_OPCODE_GETTABLE_S);
        }
        if (opcode(word) == HKS_OPCODE_SETTABLE || opcode(word) == HKS_OPCODE_SETTABLE_BK)
        {
            unsigned b = operandB(word);
            if (stringConstant(consts, b))
                instruction = word = (static_cast<unsigned short>(instruction) & 255u) |
                                     (unsigned(size_t(b) << 17) & 0x1fe0000u) | (word & 0x1ff00u) |
                                     (unsigned(HKS_OPCODE_SETFIELD) << 25);
            else
                instruction = word = SET_INSN_OPCODE(word, HKS_OPCODE_SETTABLE_S);
        }
        if (opcode(word) == HKS_OPCODE_CALL)
            instruction = word = SET_INSN_OPCODE(word, HKS_OPCODE_CALL_I);
        if (opcode(word) == HKS_OPCODE_TAILCALL)
            instruction = word = SET_INSN_OPCODE(word, HKS_OPCODE_TAILCALL_I);
    }

    const size_t bytes = sizeof(unsigned) * numInstructions;
    unsigned* properties = static_cast<unsigned*>(getMemoryNoHeader(s, bytes, instructionProperties));
    hkbInternal_hks_identifyLeaders(numInstructions, instructions, properties);

    for (unsigned i = 0; int(i) < numInstructions; ++i)
    {
        if (int(i) <= 0 || properties[i])
            continue;
        int previous = i - 1;
        while (opcode(instructions[previous]) == HKS_OPCODE_DATA && previous > 0)
            --previous;
        const unsigned& producer = instructions[previous];
        if (!hkbInternal_hks_s_opcodeDesc[opcode(producer)].writesResult)
            continue;
        unsigned& word = instructions[i];
        unsigned consumerOpcode = static_cast<signed char>(word >> 25) & 127;
        ptrdiff_t specialized = hkbInternal_hks_s_opcodeDesc[consumerOpcode].specializedOpcode;
        if (int(specialized) == HKS_OPCODE_MAX)
            continue;
        const OpcodeInfo& info = hkbInternal_hks_s_opcodeDesc[specialized];
        if ((info.inputMode == 1 && ((operandA(producer) ^ operandA(word)) == 0)) ||
            (info.inputMode == 2 && (((operandB(word) ^ static_cast<unsigned short>(producer)) & 255) == 0)))
            word = SET_INSN_OPCODE(word, info.opcode);
    }
    s->m_global->m_memory.release(properties, bytes, instructionProperties);
}
}
}
}   // namespace ns_hkbInternal_hks_specialize_instruction_sequence

// @f4 0x141a1e4f0
namespace ns_hkbInternal_hks_Compiler {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?Compiler@hks@hkbInternal@@YAHPEAUlua_State@2@AEBUHksCompilerSettings@2@P6APEBD0PEAXPEA_K@Z2PEBD@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;

		void push(const hkbInternal::HksObject& obj)
		{
			hkbInternal::HksObject* t = top;
			*t = obj;
			top = t + 1;
		}
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal { namespace hks {
	class ChunkList
	{
	public:
		hkbInternal::hks::ChunkHeader m_head;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights
	{
		int m_removeString;
		int m_finalizeUserdataNoMM;
		int m_finalizeUserdataGcMM;
		int m_cleanCoroutine;
		int m_removeWeak;
		int m_markObject;
		int m_traverseString;
		int m_traverseUserdata;
		int m_traverseCoroutine;
		int m_traverseWeakTable;
		int m_freeChunk;
		int m_sweepTraverse;
	};
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector
	{
	public:
		struct GreyStack;
		struct RemarkStack;
		struct ResumeStack;
		struct WeakStack;
		struct ResumeStack
		{
			hkbInternal::hks::ResumeData_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		struct GreyStack
		{
			hkbInternal::HksObject* m_storage;
			unsigned __int64 m_numEntries;
			unsigned __int64 m_numAllocated;
		};
		struct RemarkStack
		{
			hkbInternal::hks::HashTable** m_storage;
			unsigned __int64 m_numAllocated;
			unsigned __int64 m_numEntries;
		};
		struct WeakStack
		{
			hkbInternal::hks::WeakStack_Entry* m_storage;
			int m_numEntries;
			unsigned int m_numAllocated;
		};
		int m_target;
		int m_stepsLeft;
		int m_stepLimit;
		hkbInternal::hks::HksGcWeights m_costs;
		int m_unit;
		_SETJMP_FLOAT128 (*m_jumpPoint)[16];
		hkbInternal::lua_State* m_mainState;
		hkbInternal::lua_State* m_finalizerState;
		hkbInternal::hks::MemoryManager* m_memory;
		int m_phase;
		hkbInternal::hks::GarbageCollector::ResumeStack m_resumeStack;
		hkbInternal::hks::GarbageCollector::GreyStack m_greyStack;
		hkbInternal::hks::GarbageCollector::RemarkStack m_remarkStack;
		hkbInternal::hks::GarbageCollector::WeakStack m_weakStack;
		int m_finalizing;
		hkbInternal::HksObject m_safeTableValue;
		hkbInternal::lua_State* m_startOfStateStackList;
		hkbInternal::lua_State* m_endOfStateStackList;
		hkbInternal::lua_State* m_currentState;
		hkbInternal::HksObject m_safeValue;
		void* m_compiler;
		void* m_bytecodeReader;
		void* m_bytecodeWriter;
		int m_pauseMultiplier;
		int m_stepMultiplier;
		bool m_stopped;
		void* m_gcPolicy;
		unsigned __int64 m_pauseTriggerMemoryUsage;
		int m_stepTriggerCountdown;
		unsigned int m_stringTableIndex;
		unsigned int m_stringTableSize;
		hkbInternal::hks::UserData* m_lastBlackUD;
		hkbInternal::hks::UserData* m_activeUD;
	};
}}
namespace hkbInternal { namespace hks {
	class MemoryManager
	{
	public:
		enum ChunkColor {};
		void* m_allocator;
		void* m_allocatorUd;
		hkbInternal::hks::MemoryManager::ChunkColor m_chunkColor;
		unsigned __int64 m_used;
		unsigned __int64 m_highwatermark;
		hkbInternal::hks::ChunkList m_allocationList;
		hkbInternal::hks::ChunkList m_sweepList;
		hkbInternal::hks::ChunkHeader* m_lastKeptChunk;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	struct ProtoList
	{
		hkbInternal::hks::StructProto** m_protoList;
		unsigned short m_protoSize;
		unsigned short m_protoAllocSize;
	};
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData
	{
		struct Stats;
		struct Stats
		{
			unsigned __int64 hksTime;
			unsigned __int64 callbackTime;
			unsigned __int64 gcTime;
			unsigned __int64 cFinalizerTime;
			unsigned __int64 compilerTime;
			unsigned int hkssTimeSamples;
			unsigned int callbackTimeSamples;
			unsigned int gcTimeSamples;
			unsigned int compilerTimeSamples;
			unsigned int num_newuserdata;
			unsigned int num_tablerehash;
			unsigned int num_pushstring;
			unsigned int num_pushcfunction;
			unsigned int num_newtables;
		};
		__int64 stackDepth;
		__int64 callbackDepth;
		unsigned __int64 lastTimer;
		hkbInternal::hks::RuntimeProfileData::Stats frameStats;
		unsigned __int64 gcStartTime;
		unsigned __int64 finalizerStartTime;
		unsigned __int64 compilerStartTime;
		unsigned __int64 compilerStartGCTime;
		unsigned __int64 compilerStartGCFinalizerTime;
		unsigned __int64 compilerCallbackStartTime;
		__int64 compilerDepth;
		void* outFile;
		hkbInternal::lua_State* rootState;
	};
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache
	{
	public:
		hkbInternal::HksObject m_objects[41];
	};
}}
namespace hkbInternal { namespace hks {
	class StringTable
	{
	public:
		hkbInternal::hks::StringPinner * pushPinnedStack(hkbInternal::lua_State * s);
		void popPinnedStack(hkbInternal::lua_State * s);
		hkbInternal::hks::InternString** m_data;
		unsigned int m_count;
		unsigned int m_mask;
		hkbInternal::hks::StringPinner* m_pinnedStrings;
	};
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal
	{
		hkbInternal::hks::MemoryManager m_memory;
		hkbInternal::hks::GarbageCollector m_collector;
		hkbInternal::hks::StringTable m_stringTable;
		hkbInternal::HksBytecodeSharingMode m_bytecodeSharingMode;
		unsigned int m_tableVersionInitializer;
		hkbInternal::HksObject m_registry;
		hkbInternal::hks::ProtoList m_protoList;
		hkbInternal::hks::HashTable* m_structProtoByName;
		hkbInternal::hks::ChunkList m_userDataList;
		hkbInternal::lua_State* m_root;
		hkbInternal::hks::StaticStringCache m_staticStringCache;
		hkbInternal::hks::DebugInstance* m_debugger;
		void* m_profiler;
		hkbInternal::hks::RuntimeProfileData m_runProfilerData;
		hkbInternal::HksCompilerSettings m_compilerSettings;
		void* m_panicFunction;
		hkbInternal::LuaPlus::LuaObject* m_luaplusObjectList;
		int m_heapAssertionFrequency;
		int m_heapAssertionCount;
		void* m_logFunction;
		hkbInternal::HksBytecodeEndianness m_bytecodeDumpEndianness;
	};
}}
namespace hkbInternal {
	struct hksInstruction
	{
		unsigned int code;
	};
}
namespace hkbInternal { namespace hks {
	int Compiler(hkbInternal::lua_State * s, hkbInternal::HksCompilerSettings const & options, char const * (__cdecl*)(hkbInternal::lua_State *,void *,unsigned __int64 *), void * data, char const * chunkName);
}}
namespace hkbInternal { namespace hks {
	int runProtectedAndFixStack(hkbInternal::lua_State * s, void (__cdecl*)(hkbInternal::lua_State *,void *,int,hkbInternal::hksInstruction const *), void * arg, int numResults);
}}
extern "C" void hkbInternal_hks_CompilerFunc(hkbInternal::lua_State* s, void* arg, int n, const hkbInternal::hksInstruction* pc);
namespace hkbInternal { namespace hks {
struct CompilerArgs
{
    const HksCompilerSettings* options;
    const char* (*reader)(lua_State*, void*, unsigned __int64*);
    void* data;
    const char* chunkName;
};
int Compiler(lua_State* s, const HksCompilerSettings& options, const char* (*reader)(lua_State*, void*, unsigned __int64*), void* data, const char* chunkName)
{
    CompilerArgs pd;
    pd.options = &options;
    pd.reader = reader;
    pd.data = data;
    pd.chunkName = chunkName;
    if (!s->m_global->m_stringTable.pushPinnedStack(s))
    {
        s->m_apistack.push(s->m_global->m_staticStringCache.m_objects[21]);
        return -200;
    }
    int r = runProtectedAndFixStack(s, hkbInternal_hks_CompilerFunc, &pd, 1);
    s->m_global->m_stringTable.popPinnedStack(s);
    return r;
}
}}
}   // namespace ns_hkbInternal_hks_Compiler

// @f4 0x141a1e5b0
namespace ns_hkbInternal_hks_HksCharacterBuffer_ctor {
struct Range {
    void* begin;
    void* current;
    void* end;
    void* unk18;
};

void* hkbInternal_hks_getMemoryNoHeader(void* begin, void* end, uint32_t size);

Range* hkbInternal_hks_HksCharacterBuffer_ctor(Range* self, void* begin, void* end)
{
    self->begin = begin;
    self->unk18 = 0;
    self->end = end;
    self->current = hkbInternal_hks_getMemoryNoHeader(begin, end, 0xd);
    return self;
}
}   // namespace ns_hkbInternal_hks_HksCharacterBuffer_ctor

// @f4 0x141a1e600
namespace ns_hkbInternal_hks_HksCharacterBuffer_dtor {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_MemoryManager_release(void*, void*, void*, int);

int hkbInternal_hks_HksCharacterBuffer_dtor(Object* apArg1)
{
    hkbInternal_hks_MemoryManager_release(apArg1->m0->m10, apArg1->m8, apArg1->m10, 0xd);
    apArg1->m10 = 0;
    apArg1->m8 = 0;
    return 0;
}
}   // namespace ns_hkbInternal_hks_HksCharacterBuffer_dtor

// @f4 0x141a1e640
namespace ns_hkbInternal_hks_HksCharacterBuffer_reset {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};


void hkbInternal_hks_HksCharacterBuffer_reset(Object* apArg1)
{
    apArg1->m18 = 0;
}
}   // namespace ns_hkbInternal_hks_HksCharacterBuffer_reset

// @f4 0x141a1e650
namespace ns_hkbInternal_hks_HksCharacterBuffer_push {
extern "C" void* hkbInternal_hks_getMemoryNoHeader(void* luaState, uint64_t size, uint32_t type);
extern "C" void hkbInternal_hks_MemoryManager_release(void* manager, void* buffer, uint64_t size, uint32_t type);

struct CharacterBuffer
{
    void* luaState;
    char* data;
    uint64_t capacity;
    uint64_t size;
};

int hkbInternal_hks_HksCharacterBuffer_push(CharacterBuffer* self, uint8_t ch)
{
    if (self->size >= self->capacity)
    {
        uint64_t newCapacity = self->capacity + self->capacity;
        char* newData = (char*)hkbInternal_hks_getMemoryNoHeader(self->luaState, newCapacity, 13);
        if (!newData)
            return 0;
        memcpy(newData, self->data, self->capacity);
        void** luaWords = (void**)self->luaState;
        hkbInternal_hks_MemoryManager_release(luaWords[2], self->data, self->capacity, 13);
        self->data = newData;
        self->capacity = newCapacity;
    }
    self->data[self->size] = ch;
    ++self->size;
    return 1;
}
}   // namespace ns_hkbInternal_hks_HksCharacterBuffer_push

// @f4 0x141a1e700
namespace ns_hkbInternal_hks_HksCharacterBuffer_pop {
namespace hkbInternal {
namespace hks {

class HksCharacterBuffer {
public:
    void getDataLen() const;
private:
    void* m_state;                      // 0x00
    char* m_buffer;                     // 0x08
    unsigned __int64 m_bufferSize;      // 0x10
    mutable unsigned __int64 m_dataLen; // 0x18
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a1e700
void hkbInternal::hks::HksCharacterBuffer::getDataLen() const
{
    --m_dataLen;
}
}   // namespace ns_hkbInternal_hks_HksCharacterBuffer_pop

// @f4 0x141a1e710
namespace ns_hkbInternal_hks_HksCharacterBuffer_getBuffer {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkbInternal_hks_HksCharacterBuffer_getBuffer();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkbInternal_hks_HksCharacterBuffer_getBuffer()
{
    return form;
}
}   // namespace ns_hkbInternal_hks_HksCharacterBuffer_getBuffer

// @f4 0x141a1e720
namespace ns_hkbInternal_hks_HksCharacterBuffer_getDataLen {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* hkbInternal_hks_HksCharacterBuffer_getDataLen();
};

void* Unk::hkbInternal_hks_HksCharacterBuffer_getDataLen() {
    return unk18;
}
}   // namespace ns_hkbInternal_hks_HksCharacterBuffer_getDataLen

// @f4 0x141a1e730
namespace ns_hkbInternal_hks_HksCharacterBuffer_setDataLen {
// Object that keeps a reference-counted pointer at 0x18; the leading fields are not known yet.
class RefPtrHandle {
public:
    void hkbInternal_hks_HksCharacterBuffer_setDataLen(void* object);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Stores the object pointer without taking a reference.
void RefPtrHandle::hkbInternal_hks_HksCharacterBuffer_setDataLen(void* object) {
    unk18 = object;
}
}   // namespace ns_hkbInternal_hks_HksCharacterBuffer_setDataLen

// @f4 0x141a1e740
namespace ns_hkbInternal_hks_HksCharacterBuffer_replaceChar {
struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint64_t unk10;
    uint64_t size;
};

void hkbInternal_hks_HksCharacterBuffer_replaceChar(ByteBuffer* buffer, uint8_t from, uint8_t to)
{
    uint64_t i = 0;
    if (buffer->size > 0) {
        do {
            if (buffer->data[i] == from)
                buffer->data[i] = to;
            ++i;
        } while (i < buffer->size);
    }
}
}   // namespace ns_hkbInternal_hks_HksCharacterBuffer_replaceChar

// @f4 0x141a1e770
namespace ns_hkbInternal_hks_CompilerReader_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

void hkbInternal_hks_CompilerReader_advance(Object*, void*, void*, void*);

void* hkbInternal_hks_CompilerReader_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->m10 = apArg4;
    apArg1->m28 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    hkbInternal_hks_CompilerReader_advance(apArg1, apArg2, apArg3, apArg4);
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CompilerReader_ctor

// @f4 0x141a1e7c0
namespace ns_hkbInternal_hks_CompilerReader_getNext {
namespace hkbInternal {
struct lua_State;
namespace hks {
class CompilerReader {
public:
    enum StreamState { kNone };
    char getNext();
protected:
    void advance();
public:
    lua_State* m_state;          // 00
    void* m_reader;              // 08
    void* m_userData;            // 10
    size_t m_bytesRemaining;     // 18
    const char* m_bufferPos;     // 20
    StreamState m_streamState;   // 28
    char m_currentByte;          // 2c
    char m_lastByte;             // 2d
};
}}

// src: PC_PDB_2019 0x141a1e7c0
char hkbInternal::hks::CompilerReader::getNext() {
    ++m_bufferPos;
    --m_bytesRemaining;
    char c = m_currentByte;
    if (m_bytesRemaining == 0) {
        advance();
    } else {
        m_lastByte = c;
        m_currentByte = *m_bufferPos;
    }
    return c;
}
}   // namespace ns_hkbInternal_hks_CompilerReader_getNext

// @f4 0x141a1e800
namespace ns_hkbInternal_hks_CompilerReader_skipNext {
struct Reader_141a1e860;

struct Reader_141a1e800
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t remaining;
    uint64_t cursor;
    uint32_t unk28;
    uint8_t current;
    uint8_t previous;
};
void hkbInternal_hks_CompilerReader_advance(Reader_141a1e860*);

void hkbInternal_hks_CompilerReader_skipNext(Reader_141a1e800* reader)
{
    ++reader->cursor;
    if (--reader->remaining == 0)
    {
        hkbInternal_hks_CompilerReader_advance(reinterpret_cast<Reader_141a1e860*>(reader));
    }
    else
    {
        reader->previous = reader->current;
        reader->current = *(uint8_t*)reader->cursor;
    }
}
}   // namespace ns_hkbInternal_hks_CompilerReader_skipNext

// @f4 0x141a1e830
namespace ns_hkbInternal_hks_CompilerReader_peekNext {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};


int hkbInternal_hks_CompilerReader_peekNext(Object* apArg1)
{
    return apArg1->m20->m0;
}
}   // namespace ns_hkbInternal_hks_CompilerReader_peekNext

// @f4 0x141a1e840
namespace ns_hkbInternal_hks_CompilerReader_hasMore {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


bool hkbInternal_hks_CompilerReader_hasMore(Object* apArg1)
{
    return (apArg1->m28 == 0);
}
}   // namespace ns_hkbInternal_hks_CompilerReader_hasMore

// @f4 0x141a1e850
namespace ns_hkbInternal_hks_CompilerReader_peekLast {
// src: PC_PDB_2019 0x141a1e850
namespace hkbInternal {
namespace hks {
class CompilerReader {
public:
    char peekLast() const;
};
}
}

char hkbInternal::hks::CompilerReader::peekLast() const
{
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x2d);
}
}   // namespace ns_hkbInternal_hks_CompilerReader_peekLast

// @f4 0x141a1e860
namespace ns_hkbInternal_hks_CompilerReader_advance {
struct Reader_141a1e860
{
    void* context;
    void* (*read)(void* context, void* arg, void** out);
    void* unk10;
    void* data;
    void* cursor;
    uint32_t unk28;
    uint8_t state2c;
    uint8_t prevState2d;
};

void hkbInternal_hks_CompilerReader_advance(Reader_141a1e860* reader)
{
    void* out;
    void* result = reader->read(reader->context, reader->unk10, &out);

    if (result != 0 && out != 0)
    {
        reader->data = out;
        uint8_t oldState = reader->state2c;
        reader->cursor = result;
        reader->prevState2d = oldState;
        reader->state2c = *(uint8_t*)result;
    }
    else
    {
        uint8_t oldState = reader->state2c;
        reader->unk28 = 1;
        reader->data = 0;
        reader->prevState2d = oldState;
        reader->state2c = 0;
    }
}
}   // namespace ns_hkbInternal_hks_CompilerReader_advance

// @f4 0x141a1e8d0
namespace ns_hkbInternal_hks_CompilerToken_toString {
// src: PC_PDB_2019 0x141a1e8d0
extern const char* hkbInternal_hks_CompilerLexer_c_tokenNames[]; // token names, indexed from 0x400001
extern char string_1729; // printable character format

namespace hkbInternal {

void hkss_stringCopy(char* dest, unsigned __int64 destLen, const char* src);
int hkss_stringPrint(char* dest, unsigned __int64 destLen, const char* fmt, ...);

namespace hks {

class CompilerToken
{
public:
    int m_type;
    int m_pad;
    void* m_data;
    void toString(char* outBuffer, unsigned __int64 outBufferLen) const;
};

void CompilerToken::toString(char* outBuffer, unsigned __int64 outBufferLen) const
{
    if (m_type < 0x400001)
    {
        unsigned char c = (unsigned char)m_type;
        if (iscntrl(c))
            hkss_stringPrint(outBuffer, outBufferLen, "char(%u)", m_type);
        else
            hkss_stringPrint(outBuffer, outBufferLen, &string_1729, (char)c);
    }
    else
    {
        hkss_stringCopy(outBuffer, outBufferLen, hkbInternal_hks_CompilerLexer_c_tokenNames[m_type - 0x400001]);
    }
}

} }
}   // namespace ns_hkbInternal_hks_CompilerToken_toString

// @f4 0x141a1e970
namespace ns_hkbInternal_hks_TrivialHash_getToken {
namespace hkbInternal
{
    namespace hks
    {
        class TrivialHash
        {
        public:
            static int getToken(const char* token, unsigned __int64 tokenLen);
            static unsigned int hashString(const char* str, unsigned __int64 len);
        };
    }
}

// One keyword of the script lexer: its token id, its spelling and length.
struct TokenEntry
{
    int token;
    char name[11];
    unsigned char length;
};

extern const TokenEntry hkbInternal_hks_TrivialHash_m_tokens[];  // keyword table
extern const int hkbInternal_hks_TrivialHash_m_hashedTokens[];                // hash -> keyword index

// src: PC_PDB_2019 0x141a1e970
int hkbInternal::hks::TrivialHash::getToken(const char* token, unsigned __int64 tokenLen)
{
    if (tokenLen > 10)
        goto fail;
    const int i = hkbInternal_hks_TrivialHash_m_hashedTokens[hashString(token, tokenLen)];
    if (tokenLen != hkbInternal_hks_TrivialHash_m_tokens[i].length)
        goto fail;
    switch (tokenLen)
    {
    case 10:
        if (token[9] != hkbInternal_hks_TrivialHash_m_tokens[i].name[9])
            goto fail;
    case 9:
        if (token[8] != hkbInternal_hks_TrivialHash_m_tokens[i].name[8])
            goto fail;
    case 8:
        if (token[7] != hkbInternal_hks_TrivialHash_m_tokens[i].name[7])
            goto fail;
    case 7:
        if (token[6] != hkbInternal_hks_TrivialHash_m_tokens[i].name[6])
            goto fail;
    case 6:
        if (token[5] != hkbInternal_hks_TrivialHash_m_tokens[i].name[5])
            goto fail;
    case 5:
        if (token[4] != hkbInternal_hks_TrivialHash_m_tokens[i].name[4])
            goto fail;
    case 4:
        if (token[3] != hkbInternal_hks_TrivialHash_m_tokens[i].name[3])
            goto fail;
    case 3:
        if (token[2] != hkbInternal_hks_TrivialHash_m_tokens[i].name[2])
            goto fail;
    case 2:
        if (token[1] != hkbInternal_hks_TrivialHash_m_tokens[i].name[1])
            goto fail;
    case 1:
        if (token[0] != hkbInternal_hks_TrivialHash_m_tokens[i].name[0])
            goto fail;
    }
    return hkbInternal_hks_TrivialHash_m_tokens[i].token;
fail:
    return -1;
}
}   // namespace ns_hkbInternal_hks_TrivialHash_getToken

// @f4 0x141a1eac0
namespace ns_hkbInternal_hks_TrivialHash_hashString {
uint32_t hkbInternal_hks_TrivialHash_hashString(const uint8_t* data, uint64_t length)
{
    uint32_t eax = 0x3be7d3e7;
    uint64_t index = 0;
    while (index < length)
    {
        int32_t ch = (int8_t)data[index];
        uint32_t shiftedLeft = eax << 5;
        uint32_t shiftedRight = eax >> 2;
        uint32_t sum = (uint32_t)ch + shiftedLeft + shiftedRight;
        eax = eax ^ sum;
        index++;
    }

    uint32_t ecx = eax;
    uint64_t r8 = (uint64_t)eax;
    r8 = r8 >> 0x1d;
    r8 = r8 ^ (uint64_t)ecx;
    r8 = r8 >> 1;
    r8 = r8 ^ (uint64_t)ecx;

    uint64_t dividend = r8;
    uint64_t quotient = dividend / 23;
    uint64_t product = quotient * 23;
    uint32_t result = (uint32_t)(dividend - product);
    return result;
}
}   // namespace ns_hkbInternal_hks_TrivialHash_hashString

// @f4 0x141a1eb40
namespace ns_hkbInternal_hks_TrivialHash_tokenHashmapInit {
extern const char* const hkbInternal_hks_CompilerLexer_c_tokenNames[23]; // the script lexer's token names

namespace hkbInternal
{
	namespace hks
	{
		struct TrivialHash
		{
			static unsigned int hashString(const char* str, size_t len);
			static int tokenHashmapInit(unsigned int position);
		};

		// src: PC_PDB_2019 0x141a1eb40
		int TrivialHash::tokenHashmapInit(unsigned int position)
		{
			for (size_t i = 0; i < 23; ++i)
			{
				const char* token = hkbInternal_hks_CompilerLexer_c_tokenNames[i];
				if (hashString(token, strlen(token)) == position)
					return (int)i;
			}
			*(char*)0 = 0; // unreachable: every position has a token
			return 0;
		}
	}
}
}   // namespace ns_hkbInternal_hks_TrivialHash_tokenHashmapInit

// @f4 0x141a1ebc0
namespace ns_hkbInternal_hks_CompilerLexer_ctor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkbInternal_hks_HksCharacterBuffer_ctor(uint64_t, uint64_t, uint64_t);

uint64_t * hkbInternal_hks_CompilerLexer_ctor(uint64_t *argument1,uint64_t argument2,uint64_t *argument3,uint64_t argument4, int64_t *argument5)
{
  uint64_t value1;

  *argument1 = argument2;
  hkbInternal_hks_HksCharacterBuffer_ctor((uint64_t)(argument1 + 1), (uint64_t)(argument2), (uint64_t)(0x400));
  argument1[5] = *argument3;
  argument1[6] = argument3[1];
  argument1[7] = argument3[2];
  argument1[8] = argument3[3];
  argument1[9] = argument3[4];
  value1 = argument3[5];
  *(uint32_t *)(argument1 + 0xb) = 1;
  argument1[10] = value1;
  *(uint32_t *)((int64_t)argument1 + 0x5c) = 1;
  *(uint32_t *)(argument1 + 0xc) = 0x400024;
  *(uint32_t *)(argument1 + 0xe) = 0x400024;
  argument1[0x10] = argument4;
  argument1[0x11] = (uint64_t)argument5;
  *(uint8_t *)(argument1 + 0x12) = 0x2e;
  *(uint32_t *)((int64_t)argument1 + 0x94) = 0;
  ((Callback2V)(*(uint64_t *)(*argument5 + 0x30)))((uint64_t)(argument5), (uint64_t)(argument1));
  return argument1;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_ctor

// @f4 0x141a1ec80
namespace ns_hkbInternal_hks_CompilerLexer_readToken {
// src: PC_PDB_2019 0x141a1ec80
struct CompilerToken { int type; int pad; unsigned long long value; };
struct CompilerLexer {
  char pad0[0x58]; unsigned int m_lineNumber; unsigned int m_lastLineNumber;
  CompilerToken m_curToken; CompilerToken m_nextToken;
};
CompilerToken* hkbInternal_hks_CompilerLexer_getToken(CompilerLexer* lexer, CompilerToken* out);
void hkbInternal_hks_CompilerLexer_readToken(CompilerLexer* self)
{
  self->m_lastLineNumber = self->m_lineNumber;
  if (self->m_nextToken.type != 0x400024) {
    CompilerToken empty;
    empty.type = 0x400024;
    self->m_curToken = self->m_nextToken;
    self->m_nextToken = empty;
  } else {
    CompilerToken tok;
    self->m_curToken = *hkbInternal_hks_CompilerLexer_getToken(self, &tok);
  }
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_readToken

// @f4 0x141a1ecf0
namespace ns_hkbInternal_hks_CompilerLexer_getCurrentToken {
struct Obj
{
    char pad[96];
    char f;
};

void* hkbInternal_hks_CompilerLexer_getCurrentToken(Obj* p)
{
    return &p->f;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_getCurrentToken

// @f4 0x141a1ed00
namespace ns_hkbInternal_hks_CompilerLexer_getSourceName {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
};


void* hkbInternal_hks_CompilerLexer_getSourceName(Object* apArg1)
{
    return apArg1->m80;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_getSourceName

// @f4 0x141a1ed10
namespace ns_hkbInternal_hks_CompilerLexer_getLineNumber {
// src: PC_PDB_2019 0x141a1ed10  unsigned int hkbInternal::hks::CompilerLexer::getLineNumber() const
struct hkbInternal_hks_CompilerLexer_getLineNumber
{
    uint8_t pad0[0x58];   // 0x00
    int value;                // 0x58
    int get() const;
};

int hkbInternal_hks_CompilerLexer_getLineNumber::get() const
{
    return value;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_getLineNumber

// @f4 0x141a1ed20
namespace ns_hkbInternal_hks_CompilerLexer_getCurrentTokBuffer {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* hkbInternal_hks_CompilerLexer_getCurrentTokBuffer(Object* object)
{
    return &object->unk08;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_getCurrentTokBuffer

// @f4 0x141a1ed30
namespace ns_hkbInternal_hks_CompilerLexer_signalError {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x88];
    Object2* m88; // +0x88
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void hkbInternal_hks_CompilerLexer_signalError(Object* apArg1)
{
    apArg1->m88->vf1();
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_signalError

// @f4 0x141a1ed50
namespace ns_hkbInternal_hks_CompilerLexer_peekNextToken {
struct Object2 {
    uint64_t first;
    uint64_t second;
};

struct Object {
    uint8_t unk00[0x70];
    Object2 pair;
};

Object2* hkbInternal_hks_CompilerLexer_getToken(Object* self, Object2* out);

Object2* hkbInternal_hks_CompilerLexer_peekNextToken(Object* self)
{
    Object2 local;
    Object2* result = hkbInternal_hks_CompilerLexer_getToken(self, &local);
    uint64_t* dst = &self->pair.first;
    dst[0] = result->first;
    dst[1] = result->second;
    return &self->pair;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_peekNextToken

// @f4 0x141a1ed90
namespace ns_hkbInternal_hks_CompilerLexer_readFirstToken {
extern "C" void hkbInternal_hks_HksCharacterBuffer_reset(void* p);          // HksCharacterBuffer::reset
extern "C" int hkbInternal_hks_CompilerReader_hasMore(void* p);           // CompilerReader::hasMore
extern "C" signed char hkbInternal_hks_CompilerReader_peekNext(void* p);   // CompilerReader::peekNext
extern "C" void* hkbInternal_hks_CompilerLexer_getToken(void* self, void* out);  // CompilerLexer::getToken
extern "C" void* hkbInternal_hks_CompilerLexer_readBOM(void* self, void* out);  // CompilerLexer::readBOM

struct CompilerToken {
    uint64_t a;
    uint64_t b;
};

class CompilerLexer {
public:
    void readFirstToken();
};

// src: PC_PDB_2019 0x141a1ed90
void CompilerLexer::readFirstToken() {
    hkbInternal_hks_HksCharacterBuffer_reset(reinterpret_cast<char*>(this) + 8);

    CompilerToken tokenA;   // rsp+0x20
    CompilerToken tokenB;   // rsp+0x30

    if (!hkbInternal_hks_CompilerReader_hasMore(reinterpret_cast<char*>(this) + 0x28)) {
        *reinterpret_cast<uint32_t*>(&tokenA) = 0x00400024;
        *reinterpret_cast<CompilerToken*>(reinterpret_cast<char*>(this) + 0x60) = tokenA;
    } else {
        signed char c = hkbInternal_hks_CompilerReader_peekNext(reinterpret_cast<char*>(this) + 0x28);
        if (c == (signed char)0xef || (unsigned char)(c + 2) <= 2) {
            void* r = hkbInternal_hks_CompilerLexer_readBOM(this, &tokenB);
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x60) = *reinterpret_cast<uint64_t*>(r);
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x68) = *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(r) + 8);
        } else {
            void* r = hkbInternal_hks_CompilerLexer_getToken(this, &tokenA);
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x60) = *reinterpret_cast<uint64_t*>(r);
            *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(this) + 0x68) = *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(r) + 8);
        }
    }
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_readFirstToken

// @f4 0x141a1ee30
namespace ns_hkbInternal_hks_CompilerLexer_setTextMode {
namespace hkbInternal {
struct lua_State;
namespace hks {

struct CompilerStateInterface;

struct CompilerTokens {
};

struct HksCharacterBuffer {
    unsigned __int64 m0;
    unsigned __int64 m1;
    unsigned __int64 m2;
    unsigned __int64 m3;
};

struct CompilerReader {
    unsigned __int64 m0;
    unsigned __int64 m1;
    unsigned __int64 m2;
    unsigned __int64 m3;
    unsigned __int64 m4;
    unsigned __int64 m5;
};

struct CompilerToken {
    unsigned __int64 m0;
    unsigned __int64 m1;
};

class CompilerLexer : public CompilerTokens {
public:
    enum TextModes {
        TEXT_MODE_NORMAL = 0,
        TEXT_MODE_LUA = 1
    };

    void setTextMode(TextModes textMode);

private:
    lua_State* m_state;                       // 0
    HksCharacterBuffer m_currentBuffer;       // 8
    CompilerReader m_reader;                  // 40
    unsigned int m_lineNumber;                // 88
    unsigned int m_lastLineNumber;            // 92
    CompilerToken m_curToken;                 // 96
    CompilerToken m_nextToken;                // 112
    const char* m_sourceName;                 // 128
    CompilerStateInterface* m_compilerState;  // 136
    char m_localeDecPoint;                    // 144
    TextModes m_textMode;                     // 148
};

// src: PC_PDB_2019 0x141a1ee30
void CompilerLexer::setTextMode(TextModes textMode) {
    m_textMode = textMode;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CompilerLexer_setTextMode

// @f4 0x141a1ee40
namespace ns_hkbInternal_hks_CompilerLexer_getToken {
extern "C" __declspec(dllimport) int isspace(int c);
extern "C" __declspec(dllimport) int isalpha(int c);
extern "C" __declspec(dllimport) int isdigit(int c);
extern "C" __declspec(dllimport) int isalnum(int c);

extern char string_1754;

struct CharBuffer
{
    uint8_t unk00[0x20];

    void hkbInternal_hks_HksCharacterBuffer_reset();
    void hkbInternal_hks_HksCharacterBuffer_push(char c);
    const void* hkbInternal_hks_HksCharacterBuffer_getBuffer();
    const void* hkbInternal_hks_HksCharacterBuffer_getDataLen();
};

struct Reader
{
    uint8_t unk00[0x40];

    int hkbInternal_hks_CompilerReader_hasMore() const;
    char hkbInternal_hks_CompilerReader_getNext();
    char hkbInternal_hks_CompilerReader_peekNext() const;
    void hkbInternal_hks_CompilerReader_skipNext();
};

struct Token;

struct Reporter
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(const char* message, int* code) = 0;
};

struct Token
{
    int code;
    Token() {}
};

struct Lexer
{
    void* unk00;
    CharBuffer buffer;
    Reader reader;
    uint8_t unk68[0x20];
    Reporter* unk88;
    uint8_t unk90[4];
    int32_t unk94;

    void hkbInternal_hks_CompilerLexer_signalError(const char* message);
    void hkbInternal_hks_CompilerLexer_skipNewline(char c);
    int hkbInternal_hks_CompilerLexer_skipStringSeparator(char delimiter);
    void hkbInternal_hks_CompilerLexer_readLongString(int level, int capture);
    void hkbInternal_hks_CompilerLexer_readString(char c);
    void hkbInternal_hks_CompilerLexer_readNumeral(Token* token, char c);
    void hkbInternal_hks_CompilerLexer_readTwoCharToken(Token* token, char first, char second, int code);
    void hkbInternal_hks_CompilerLexer_advanceAndSave();
    Token hkbInternal_hks_CompilerLexer_getToken();
};

bool hkbInternal_hks_HighBitIsSet(char ch);
int hkbInternal_hks_CompilerLexer_isNewline(char c);
int hkbInternal_hks_TrivialHash_getToken(const void* a, const void* b);
void hkbInternal_hks_CompilerToken_ctor(Token* token, void* context, int code, CharBuffer* buffer);

// src: PC_PDB_2019 0x141a1ee40
Token Lexer::hkbInternal_hks_CompilerLexer_getToken()
{
    Token result;
    Token* token = &result;
    int errToken[4];
    char c;
    this->buffer.hkbInternal_hks_HksCharacterBuffer_reset();
    for (;;)
    {
        if (!this->reader.hkbInternal_hks_CompilerReader_hasMore())
        {
            token->code = 0x400024;
            break;
        }
        c = this->reader.hkbInternal_hks_CompilerReader_getNext();
        if (hkbInternal_hks_HighBitIsSet(c) && this->unk94 == 1)
            this->hkbInternal_hks_CompilerLexer_signalError(&string_1754);

        switch (c)
        {
        case '\n':
        case '\r':
            this->hkbInternal_hks_CompilerLexer_skipNewline(c);
            continue;

        case '-':
            if (!this->reader.hkbInternal_hks_CompilerReader_hasMore() || this->reader.hkbInternal_hks_CompilerReader_peekNext() != '-')
            {
                token->code = '-';
                return result;
            }
            this->reader.hkbInternal_hks_CompilerReader_skipNext();
            if (this->reader.hkbInternal_hks_CompilerReader_hasMore() && this->reader.hkbInternal_hks_CompilerReader_peekNext() == '[')
            {
                int level = this->hkbInternal_hks_CompilerLexer_skipStringSeparator(this->reader.hkbInternal_hks_CompilerReader_getNext());
                if (this->reader.hkbInternal_hks_CompilerReader_hasMore())
                    this->reader.hkbInternal_hks_CompilerReader_skipNext();
                this->buffer.hkbInternal_hks_HksCharacterBuffer_reset();
                if (level >= 0)
                {
                    this->hkbInternal_hks_CompilerLexer_readLongString(level, 0);
                    this->buffer.hkbInternal_hks_HksCharacterBuffer_reset();
                    continue;
                }
            }
            while (this->reader.hkbInternal_hks_CompilerReader_hasMore() && !hkbInternal_hks_CompilerLexer_isNewline(this->reader.hkbInternal_hks_CompilerReader_peekNext()))
                this->reader.hkbInternal_hks_CompilerReader_skipNext();
            continue;

        case '[':
        {
            int level = this->hkbInternal_hks_CompilerLexer_skipStringSeparator('[');
            if (level < 0)
            {
                if (level == -1)
                {
                    token->code = '[';
                    return result;
                }
                errToken[0] = 0x400023;
                this->unk88->unk10("invalid long string delimiter", errToken);
                continue;
            }
            this->reader.hkbInternal_hks_CompilerReader_skipNext();
            this->buffer.hkbInternal_hks_HksCharacterBuffer_reset();
            this->hkbInternal_hks_CompilerLexer_readLongString(level, 1);
            hkbInternal_hks_CompilerToken_ctor(token, this->unk00, 0x400023, &this->buffer);
            return result;
        }

        case '=':
            this->hkbInternal_hks_CompilerLexer_readTwoCharToken(token, '=', '=', 0x40001b);
            return result;
        case '<':
            this->hkbInternal_hks_CompilerLexer_readTwoCharToken(token, '<', '=', 0x40001d);
            return result;
        case '>':
            this->hkbInternal_hks_CompilerLexer_readTwoCharToken(token, '>', '=', 0x40001c);
            return result;
        case '~':
            this->hkbInternal_hks_CompilerLexer_readTwoCharToken(token, '~', '=', 0x40001e);
            return result;

        case '"':
        case '\'':
            this->hkbInternal_hks_CompilerLexer_readString(c);
            hkbInternal_hks_CompilerToken_ctor(token, this->unk00, 0x400023, &this->buffer);
            return result;

        case '.':
            if (this->reader.hkbInternal_hks_CompilerReader_hasMore() && this->reader.hkbInternal_hks_CompilerReader_peekNext() == '.')
            {
                this->reader.hkbInternal_hks_CompilerReader_skipNext();
                if (this->reader.hkbInternal_hks_CompilerReader_hasMore() && this->reader.hkbInternal_hks_CompilerReader_peekNext() == '.')
                {
                    this->reader.hkbInternal_hks_CompilerReader_skipNext();
                    token->code = 0x40001a;
                    return result;
                }
                token->code = 0x400019;
                return result;
            }
            if (!this->reader.hkbInternal_hks_CompilerReader_hasMore() ||
                isdigit(static_cast<unsigned char>(this->reader.hkbInternal_hks_CompilerReader_peekNext())))
            {
                this->hkbInternal_hks_CompilerLexer_readNumeral(token, '.');
                return result;
            }
            token->code = '.';
            return result;

        default:
            if (isspace(static_cast<unsigned char>(c)))
                continue;
            if (isalpha(static_cast<unsigned char>(c)) || c == '_')
            {
                this->buffer.hkbInternal_hks_HksCharacterBuffer_push(c);
                while (this->reader.hkbInternal_hks_CompilerReader_hasMore())
                {
                    if (!isalnum(static_cast<unsigned char>(this->reader.hkbInternal_hks_CompilerReader_peekNext())) &&
                        this->reader.hkbInternal_hks_CompilerReader_peekNext() != '_')
                        break;
                    this->hkbInternal_hks_CompilerLexer_advanceAndSave();
                }
                const void* first = this->buffer.hkbInternal_hks_HksCharacterBuffer_getDataLen();
                const void* second = this->buffer.hkbInternal_hks_HksCharacterBuffer_getBuffer();
                int keyword = hkbInternal_hks_TrivialHash_getToken(second, first);
                if (keyword > 0)
                {
                    token->code = keyword;
                    return result;
                }
                hkbInternal_hks_CompilerToken_ctor(token, this->unk00, 0x400022, &this->buffer);
                return result;
            }
            if (isdigit(static_cast<unsigned char>(c)))
            {
                this->hkbInternal_hks_CompilerLexer_readNumeral(token, c);
                return result;
            }
            token->code = c;
            return result;
        }
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_getToken

// @f4 0x141a33220
namespace ns_hkbInternal_hks_Serializer_unpersistReference {
namespace hkbInternal
{
	struct HksObject { uint64_t t; uint64_t v; };

	struct lua_State
	{
		uint8_t unk00[0x48];
		HksObject* m_top;       // 48
		struct Global { uint8_t unk00[0x10]; HksObject m_registry; }* m_global;  // 50
	};

	void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* res);

	namespace hks
	{
		class Serializer
		{
		public:
			void unpersistReference();
		private:
			void read(void* dst, size_t size);
			template <class T> T read()
			{
				T value;
				size_t newPos = m_pos + sizeof(T);
				if (newPos <= m_size) {
					size_t pos = m_pos;
					m_pos = newPos;
					value = *reinterpret_cast<const T*>(m_buffer + pos);
				} else {
					read(&value, sizeof(T));
				}
				return value;
			}

			lua_State* m_state;     // 00
			uint8_t unk08[0x28];
			const char* m_buffer;   // 30
			size_t m_size;          // 38
			size_t m_pos;           // 40
		};

		// src: PC_PDB_2019 0x141a33220
		void Serializer::unpersistReference()
		{
			int ref = static_cast<int>(read<int64_t>());
			lua_State* s = m_state;
			HksObject* top = s->m_top;
			hks_obj_rawgeti(s, &s->m_global->m_registry, ref, top);
			s->m_top = top + 1;
		}
	}
}
}   // namespace ns_hkbInternal_hks_Serializer_unpersistReference

// @f4 0x141a332a0
#pragma push_macro("hksi_lua_pop")
namespace ns_hkbInternal_hks_Serializer_unpersistUpValue {
namespace hkbInternal {
struct lua_State;
struct HksObject {
  unsigned t;
  union {
    void *pointer;
    size_t integer;
  } v;
};
namespace hks {
class GenericChunkHeader {
public:
  size_t mark, gcLink;
};
class UpValue : public GenericChunkHeader {
public:
  HksObject m_storage;
  HksObject *loc;
  UpValue *m_next;
};
struct UserData {
  char header[32];
  char m_data[8];
};
struct HksClosure : public GenericChunkHeader {
  char closureData[0x28];
  UpValue *m_upvalues[1];
};
struct GarbageCollector {
  char collectionSettings[0x60];
  int m_phase;
  void writeBarrier(const GenericChunkHeader *, const HksObject *);
};
struct GlobalState {
  char memory[0x58];
  GarbageCollector collector;
};
} // namespace hks
struct lua_State : public hks::GenericChunkHeader {
  hks::GlobalState *m_global;
  char callStack[0x30];
  HksObject *top, *base, *allocTop, *bottom;
  hks::UpValue *pending;
};
extern void hksi_luaL_checkstack(lua_State *, int, const char *);
extern int hksi_luaL_error(lua_State *, const char *, ...);
inline void hksi_lua_settop(lua_State *L, int idx) {
  if (idx >= 0) {
    while (L->top < L->base + idx) {
      L->top->t = 0;
      ++L->top;
    }
    L->top = L->base + idx;
  } else {
    L->top += idx + 1;
  }
}
#define hksi_lua_pop(L, n) hksi_lua_settop((L), -(n) - 1)
inline void *hksi_lua_touserdata(lua_State *L, int idx) {
  HksObject *o = L->top + idx;
  if (o >= L->base) {
    if ((o->t & 15) == 7)
      return static_cast<hks::UserData *>(o->v.pointer)->m_data;
    if ((o->t & 15) == 2)
      return o->v.pointer;
  }
  return 0;
}
namespace hks {
enum AllocTypes {};
extern void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
class Serializer {
  lua_State *m_state;
  void *m_reader;
  void *m_writer;
  void *m_readerData;
  void *m_writerData;
  size_t m_reference;
  char *m_buffer;
  size_t m_bufferSize, m_bufferPos;
  void read(void *, size_t);
  void createUnpersistReference();
  void unpersistNext();
  void unpersistReference();
  UpValue *unpersistUpValue(HksClosure *, int, lua_State *);
  int readTag() {
    if (m_bufferPos + sizeof(int) <= m_bufferSize) {
      size_t pos = m_bufferPos;
      m_bufferPos += sizeof(int);
      return *reinterpret_cast<int *>(m_buffer + pos);
    }
    int tag;
    read(&tag, sizeof(tag));
    return tag;
  }
};
// src: PC_PDB_2019 0x141a332a0
UpValue *Serializer::unpersistUpValue(HksClosure *cl, int upvalueIndex,
                                      lua_State *L) {
  hksi_luaL_checkstack(m_state, 4, 0);
  const int tag = readTag();
  UpValue *up = 0;
  switch (tag) {
  case 18: {
    up = static_cast<UpValue *>(
        getMemoryNoSweep(m_state, sizeof(UpValue), static_cast<AllocTypes>(18)));
    up->m_storage.t = 0;
    up->loc = &up->m_storage;
    up->m_next = 0;
    if (m_state->m_global->collector.m_phase == 1)
      up->mark |= 1;
    if (cl)
      cl->m_upvalues[upvalueIndex] = up;
    if (L) {
      up->m_next = L->pending;
      L->pending = up;
    }
    lua_State *state = m_state;
    HksObject *slot = state->top;
    slot->v.pointer = up;
    slot->t = 2;
    state->top = slot + 1;
    createUnpersistReference();
    --m_state->top;
    unpersistNext();
    HksObject value = m_state->top[-1];
    --m_state->top;
    up->m_storage = value;
    GarbageCollector &gc = m_state->m_global->collector;
    if (gc.m_phase == 1)
      gc.writeBarrier(up, &up->m_storage);
    break;
  }
  case 14: {
    unpersistReference();
    up = static_cast<UpValue *>(hksi_lua_touserdata(m_state, -1));
    hksi_lua_pop(m_state, 1);
    if (cl) {
      cl->m_upvalues[upvalueIndex] = up;
      GarbageCollector &gc = m_state->m_global->collector;
      if (gc.m_phase == 1)
        gc.writeBarrier(cl, up->loc);
    }
    if (L) {
      up->m_next = L->pending;
      L->pending = up;
      GarbageCollector &gc = m_state->m_global->collector;
      if (gc.m_phase == 1)
        gc.writeBarrier(L, up->loc);
    }
    break;
  }
  default:
    hksi_luaL_error(m_state, "Error parsing file - unexpected tag - %d", tag);
    break;
  }
  return up;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_unpersistUpValue
#pragma pop_macro("hksi_lua_pop")

// @f4 0x141a334c0
#pragma push_macro("LUA_ENVIRONINDEX")
#pragma push_macro("LUA_GLOBALSINDEX")
#pragma push_macro("LUA_REGISTRYINDEX")
namespace ns_hkbInternal_hks_Serializer_persistTop {
namespace hkbInternal
{
struct hksInstruction;

struct HksClosure;

union HksValue
{
    void* pUnknown00; // meaning unknown
    HksClosure* closure; // meaning guessed
    int iUnknown00; // boolean value, meaning guessed
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
class GenericChunkHeader
{
    uintptr_t uiUnknown00; // meaning unknown
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
struct HksGlobal
{
    char cUnknown000[0x1c8]; // meaning unknown
    HksObject registry; // meaning guessed
};
class CallStack
{
    struct ActivationRecord;
    ActivationRecord* pUnknown00; // meaning unknown
    ActivationRecord* pUnknown08; // meaning unknown
    ActivationRecord* pUnknown10; // meaning unknown
    const hksInstruction* pUnknown18; // meaning unknown
    const hksInstruction* pUnknown20; // meaning unknown
    int iUnknown28; // meaning unknown
};
struct ApiStack
{
    HksObject* pUnknown00; // top, meaning guessed
    HksObject* pUnknown08; // base, meaning guessed
    HksObject* pUnknown10; // allocated end, meaning guessed
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    void* pUnknown60; // meaning unknown
    void* pUnknown68; // meaning unknown
    HksObject globals; // meaning guessed
    HksObject environment; // scratch for the environment pseudo-index, meaning guessed
};

struct HksClosure : hks::ChunkHeader
{
    void* pUnknown10; // meaning unknown
    void* pUnknown18; // environment table, meaning guessed
    void* pUnknown20; // meaning unknown
    void* pUnknown28; // meaning unknown
    HksObject upvalues[1]; // meaning guessed
};

#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)

void hksi_luaL_checkstack(lua_State*, int, const char*);
HksObject hks_obj_gettable(lua_State*, HksObject, const HksObject*);
int hksi_luaL_getmetafield(lua_State*, int, const char*);
const char* hksi_lua_typename(lua_State*, int);
int hksi_luaL_error(lua_State*, const char*, ...);
void hksi_lua_call(lua_State*, int, int);

extern "C" const char string_1799[];

// @f4-second-body 0x141a540c0
inline int hksi_lua_type(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return -1;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return -1;
        }
        else
            return -1;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    int type = 6;
    int tag = o->t & 15;
    if ((unsigned)(tag - 9) > 1)
        type = tag;
    return type;
}

// @f4-second-body 0x141a51a30
inline int hksi_lua_isboolean(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    return (unsigned char)(o->t & 15) == 1;
}

// @f4-second-body 0x141a51c10
inline int hksi_lua_isfunction(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    if ((unsigned)((o->t & 15) - 9) > 1)
        return 0;
    return 1;
}

// @f4-second-body 0x141a53a50
inline int hksi_lua_toboolean(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    unsigned tag = o->t & 15;
    if (tag == 0)
        return 0;
    if (tag == 1 && o->v.iUnknown00 == 0)
        return 0;
    return 1;
}

// @f4-second-body 0x141a52cf0
inline void hksi_lua_pushvalue(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
            o = s->m_apistack.pUnknown08 + index - 1;
        else
            o = s->m_apistack.pUnknown00 + index;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    HksObject* top = s->m_apistack.pUnknown00;
    *top = *o;
    s->m_apistack.pUnknown00 = top + 1;
}

// @f4-second-body 0x141a518c0
inline void hksi_lua_gettable(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
            o = s->m_apistack.pUnknown08 + index - 1;
        else
            o = s->m_apistack.pUnknown00 + index;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    s->m_apistack.pUnknown00[-1] = hks_obj_gettable(s, *o, s->m_apistack.pUnknown00 - 1);
}

// @f4-second-body 0x141a51e00
inline int hksi_lua_isnil(lua_State* s, int index)
{
    const HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.pUnknown08 + index - 1;
            if (o >= s->m_apistack.pUnknown00)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.pUnknown00 + index;
            if (o < s->m_apistack.pUnknown08)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        o = &s->environment;
        s->environment.t = 5;
        s->environment.v.pUnknown00 = s->m_apistack.pUnknown08[-1].v.closure->pUnknown18;
    }
    else
        o = &s->m_apistack.pUnknown08[-1].v.closure->upvalues[LUA_GLOBALSINDEX - index - 1];
    if (o->t & 15)
        return 0;
    return 1;
}

// @f4-second-body 0x141a526e0
inline void hksi_lua_pop(lua_State* s, int count)
{
    s->m_apistack.pUnknown00 -= count;
}

namespace hks
{
typedef unsigned __int64 function(lua_State*, void*, void*, unsigned __int64);

class Serializer
{
    void persistTop();

    lua_State* m_state;
    function* m_reader;
    function* m_writer;
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void write(const void*, unsigned __int64);
    void persistBoolean();
    void persistLightUserData();
    void persistNumber();
    void persistString();
    void persistTable();
    void persistFunction();
    void persistUserdata();
    void persistThread();
    void persistReference(unsigned __int64);
    unsigned __int64 getReference() const;
    void createPersistReference();
};

// src: PC_PDB_2019 0x141a334c0
void Serializer::persistTop()
{
    hksi_luaL_checkstack(m_state, 4, nullptr);
    unsigned __int64 reference = getReference();
    if (reference)
    {
        persistReference(reference);
        return;
    }

    hksi_lua_pushvalue(m_state, -1);
    hksi_lua_gettable(m_state, 1);
    if (hksi_lua_isnil(m_state, -1))
    {
        hksi_lua_pop(m_state, 1);
    }
    else
    {
        int tag = 15;
        write(&tag, 4);
        persistTop();
        hksi_lua_pop(m_state, 1);
        return;
    }

    if (hksi_luaL_getmetafield(m_state, -1, "__persist"))
    {
        int isBoolean = hksi_lua_isboolean(m_state, -1);
        if (isBoolean && !hksi_lua_toboolean(m_state, -1))
        {
            lua_State* state = m_state;
            hksi_luaL_error(state, string_1799, hksi_lua_typename(state, hksi_lua_type(state, -2)));
        }
        if (hksi_lua_isfunction(m_state, -1))
        {
            hksi_lua_pushvalue(m_state, -2);
            hksi_lua_call(m_state, 1, 1);
            int tag = 16;
            write(&tag, 4);
            persistTop();
            hksi_lua_pop(m_state, 1);
            tag = 17;
            write(&tag, 4);
            return;
        }
        if (!isBoolean)
        {
            lua_State* state = m_state;
            hksi_luaL_error(state, "Unexpected type (%s) for __persist value.",
                hksi_lua_typename(state, hksi_lua_type(state, -1)));
        }
        hksi_lua_pop(m_state, 1);
    }

    int type = hksi_lua_type(m_state, -1);
    write(&type, 4);

    switch (type)
    {
    case 0:
        return;
    case 1:
        persistBoolean();
        break;
    case 2:
        persistLightUserData();
        break;
    case 3:
        persistNumber();
        break;
    case 4:
        createPersistReference();
        persistString();
        break;
    case 5:
        createPersistReference();
        persistTable();
        break;
    case 6:
        persistFunction();
        break;
    case 7:
        createPersistReference();
        persistUserdata();
        break;
    case 8:
        createPersistReference();
        persistThread();
        break;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_Serializer_persistTop
#pragma pop_macro("LUA_ENVIRONINDEX")
#pragma pop_macro("LUA_GLOBALSINDEX")
#pragma pop_macro("LUA_REGISTRYINDEX")

// @f4 0x141a33880
namespace ns_hkbInternal_hks_Serializer_persistBoolean {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct HksObject
{
    unsigned int taggedType;
    union
    {
        int boolean;
        void* pointer;
    } value;
};

class Serializer
{
    lua_State* state;
    void persistBoolean();
    void write(const void* data, size_t size);
};

inline int topAsBoolean(const lua_State* state)
{
    const unsigned char* lua = reinterpret_cast<const unsigned char*>(state);
    const HksObject* value = *reinterpret_cast<const HksObject* const*>(lua + 0x48) - 1;
    if (value < *reinterpret_cast<const HksObject* const*>(lua + 0x50))
        return 0;

    const unsigned int type = value->taggedType & 0xf;
    if (type == 0 || (type == 1 && value->value.boolean == 0))
        return 0;
    return 1;
}

// src: local symbol registry
void Serializer::persistBoolean()
{
    const int boolean = topAsBoolean(state);
    write(&boolean, sizeof(boolean));
}
}
}
}   // namespace ns_hkbInternal_hks_Serializer_persistBoolean

// @f4 0x141a338d0
namespace ns_hkbInternal_hks_Serializer_persistLightUserData {
struct ScriptValue {
    uint32_t type;
    uint32_t unk04;
    void* payload;
};

struct ScriptStack {
    uint8_t unk00[0x48];
    void* stackTop;
    void* stackBase;
};

struct ScriptContext {
    ScriptStack* stack;
};

void hkbInternal_hks_Serializer_write(ScriptContext* context, void** value, uint32_t size);

void hkbInternal_hks_Serializer_persistLightUserData(ScriptContext* context)
{
    ScriptStack* stack = context->stack;
    ScriptValue* value = (ScriptValue*)((uint8_t*)stack->stackTop - 0x10);
    void* result;

    if ((uint8_t*)value >= (uint8_t*)stack->stackBase) {
        uint32_t type = value->type & 0xf;
        if (type == 7)
            result = (uint8_t*)value->payload + 0x20;
        else if (type == 2)
            result = value->payload;
        else
            result = 0;
    } else {
        result = 0;
    }

    void* local = result;
    hkbInternal_hks_Serializer_write(context, &local, 8);
}
}   // namespace ns_hkbInternal_hks_Serializer_persistLightUserData

// @f4 0x141a33930
namespace ns_hkbInternal_hks_Serializer_persistNumber {
struct ScriptContext;

struct Inner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};

struct Outer
{
    Inner* inner;
};

float hkbInternal_hks_obj_tonumber(Inner* inner, uint64_t value);
void hkbInternal_hks_Serializer_write(ScriptContext*,void**,uint32_t);

void hkbInternal_hks_Serializer_persistNumber(Outer* outer)
{
    Inner* inner = outer->inner;
    uint64_t adjusted = inner->unk48 - 0x10;
    float value;
    if (adjusted < inner->unk50)
        value = 0.0f;
    else
        value = hkbInternal_hks_obj_tonumber(inner, adjusted);
    hkbInternal_hks_Serializer_write((ScriptContext*)outer, (void**)&value, 4);
}
}   // namespace ns_hkbInternal_hks_Serializer_persistNumber

// @f4 0x141a33980
namespace ns_hkbInternal_hks_Serializer_persistString {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad04;
    void* value;
};

struct lua_State {
    uint8_t pad00[0x48];
    HksObject* top;
    HksObject* base;
};

const char* hks_obj_tolstring(lua_State* L, HksObject* obj, unsigned __int64* len);

namespace hks {

class Serializer {
public:
    void persistString();

private:
    void write(const void* data, unsigned __int64 size);

    lua_State* m_state;
};

// src: PC_PDB_2019 0x141a33980
void Serializer::persistString() {
    unsigned __int64 length;
    const char* string;
    HksObject* top = m_state->top - 1;
    if (top < m_state->base) {
        string = 0;
    } else {
        string = hks_obj_tolstring(m_state, top, &length);
    }
    write(&length, sizeof(length));
    write(string, length);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_persistString

// @f4 0x141a339f0
namespace ns_hkbInternal_hks_Serializer_persistTable {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?persistTable@Serializer@hks@hkbInternal@@AEAAXXZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class Serializer;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class Serializer
	{
	public:
	private:
		void persistTable();
		void write(void const * source, unsigned __int64 numBytes);
		void persistTop();
	public:
		hkbInternal::lua_State* m_state;
		void* m_reader;
		void* m_writer;
		void* m_readerData;
		void* m_writerData;
		unsigned __int64 m_reference;
		const char* m_buffer;
		unsigned __int64 m_bufferSize;
		unsigned __int64 m_bufferPos;
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal {
	int hks_obj_getmetatable(hkbInternal::lua_State * s, hkbInternal::HksObject const * obj, hkbInternal::HksObject * ret);
}
namespace hkbInternal {
	void hks_obj_next(hkbInternal::lua_State * s, hkbInternal::HksObject const * tbl, hkbInternal::HksObject * key, hkbInternal::HksObject * retval);
}
inline int hksApiNext(hkbInternal::lua_State* s)
{
    hkbInternal::HksObject* p = s->m_apistack.top;
    hkbInternal::hks_obj_next(s, p - 2, p - 1, p);
    s->m_apistack.top = p + 1;
    if ((p[-1].t & 0xf) == 0)
    {
        s->m_apistack.top -= 2;
        return 0;
    }
    return 1;
}
void hkbInternal::hks::Serializer::persistTable()
{
    using namespace hkbInternal;
    hks::HashTable* tbl = m_state->m_apistack.top[-1].v.table;
    unsigned __int64 hashSize = tbl->m_mask + 1;
    unsigned __int64 arraySize = tbl->m_arraySize;
    write(&hashSize, 8);
    write(&arraySize, 8);
    lua_State* t = m_state;
    HksObject* top = t->m_apistack.top;
    if (top - 1 >= t->m_apistack.base && hks_obj_getmetatable(t, top - 1, top))
    {
        t->m_apistack.top = top + 1;
    }
    else
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        q->t = 0;
        u->m_apistack.top = q + 1;
    }
    persistTop();
    m_state->m_apistack.top -= 1;
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        q->t = 0;
        u->m_apistack.top = q + 1;
    }
    while (hksApiNext(m_state))
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        *q = q[-2];
        u->m_apistack.top = q + 1;
        persistTop();
        m_state->m_apistack.top -= 1;
        persistTop();
        m_state->m_apistack.top -= 1;
    }
    {
        lua_State* u = m_state;
        HksObject* q = u->m_apistack.top;
        q->t = 0;
        u->m_apistack.top = q + 1;
    }
    persistTop();
    m_state->m_apistack.top -= 1;
}
}   // namespace ns_hkbInternal_hks_Serializer_persistTable

// @f4 0x141a33b60
namespace ns_hkbInternal_hks_Serializer_persistMethod {
struct LuaFunction {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct StackSlot {
    uint32_t type;
    uint32_t unk04;
    void* value;
};

struct State {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    StackSlot* stackTop;
};

struct Context {
    State* state;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

extern const char string_1797[];

void* hkbInternal_hks_Serializer_getReference(Context* context, LuaFunction* function,
                    StackSlot* slot, State* state);
void hkbInternal_hks_Serializer_persistReference(Context* context, void* result);
void hkbInternal_hks_Serializer_createPersistReference(Context* context);
void hkbInternal_hks_Serializer_write(Context* context, uint32_t* code, int count);
int hkbInternal_hksi_lua_dump(State* state, void* first, void* second);
void hkbInternal_hksi_luaL_error(State* state, const char* message);

void hkbInternal_hks_Serializer_persistMethod(Context* context)
{
    State* state = context->state;
    StackSlot* slot = state->stackTop;
    LuaFunction* function = static_cast<LuaFunction*>(slot[-1].value);
    void* payload = function->unk10;
    slot->type = 2;
    slot->value = payload;
    state->stackTop = slot + 1;

    void* result = hkbInternal_hks_Serializer_getReference(context, function, slot, state);
    if (result != 0) {
        context->state->stackTop -= 1;
        hkbInternal_hks_Serializer_persistReference(context, result);
    } else {
        hkbInternal_hks_Serializer_createPersistReference(context);
        uint32_t code;
        uint32_t* codePtr = &code;
        context->state->stackTop -= 1;
        code = 0x11;
        hkbInternal_hks_Serializer_write(context, codePtr, 4);
        if (hkbInternal_hksi_lua_dump(context->state, context->unk10, context->unk20) != 0)
            hkbInternal_hksi_luaL_error(context->state, string_1797);
    }
}
}   // namespace ns_hkbInternal_hks_Serializer_persistMethod

// @f4 0x141a33c10
namespace ns_hkbInternal_hks_Serializer_persistFunction {
// hkbInternal::hks::Serializer::persistFunction
// src: PC_PDB_2019 0x141a33c10

namespace hkbInternal {

struct lua_State;
struct HksObject;
struct HksProto;
struct HksClosure;

int hksi_luaL_error(lua_State* state, const char* message, ...);
void hks_obj_getfenv(lua_State* state, const HksObject* object, HksObject* result);
int hks_obj_equal(lua_State* state, const HksObject* left, const HksObject* right);

namespace hks {

class UpValue;

class Serializer {
public:
    void persistFunction();

private:
    void persistMethod();
    void createPersistReference();
    void persistTop();
    void write(const void* data, unsigned long long size);
    void persistUpValue(UpValue* upvalue);

    lua_State* state;   // +0x00
};

}   // namespace hks
}   // namespace hkbInternal

extern "C" const char string_1798[];

namespace hkbInternal {

struct HksProto {
    unsigned char pad00[0x10];
    unsigned short numUpvalues;   // +0x10
};

struct HksClosure {
    unsigned char pad00[0x10];
    HksProto* proto;              // +0x10
    unsigned char pad18[0x20];
    hks::UpValue* upvalues[1];    // +0x38
};

struct HksObject {
    unsigned int type;            // +0x00
    unsigned int pad04;           // +0x04
    union {
        void* pointer;
        HksClosure* function;
    } value;                      // +0x08
};

struct lua_State {
    unsigned char pad00[0x48];
    HksObject* top;               // +0x48
    HksObject* base;              // +0x50
    unsigned char pad58[0x18];
    HksObject global;             // +0x70
};

inline bool hksi_lua_iscfunction(lua_State* state)
{
    const HksObject* object = state->top - 1;
    return object >= state->base && (object->type & 0xf) == 0xa;
}

inline int hksi_lua_equal_global(lua_State* L)
{
    const HksObject* object = L->top - 1;
    if (object < L->base)
        return 0;
    return hks_obj_equal(L, object, &L->global);
}

inline void hksi_lua_pushnil(lua_State* L)
{
    HksObject* top = L->top;
    top->type = 0;
    L->top = top + 1;
}

namespace hks {

void Serializer::persistFunction()
{
    if (hksi_lua_iscfunction(state)) {
        HksClosure* closure = state->top[-1].value.function;
        hksi_luaL_error(state, string_1798, closure->proto);
    }

    persistMethod();
    createPersistReference();

    {
        lua_State* L = state;
        HksObject* top = L->top;
        if (top - 1 < L->base)
            top->type = 0;
        else
            hks_obj_getfenv(L, top - 1, top);
        L->top = top + 1;
    }

    if (hksi_lua_equal_global(state)) {
        state->top--;
        hksi_lua_pushnil(state);
    }

    persistTop();

    state->top--;
    HksClosure* closure = state->top[-1].value.function;
    int count = closure->proto->numUpvalues;
    write(&count, 4);
    for (int i = 0; i < count; ++i)
        persistUpValue(closure->upvalues[i]);
}

}   // namespace hks
}   // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_persistFunction

// @f4 0x141a33d50
namespace ns_hkbInternal_hks_Serializer_persistUserdata {
namespace hkbInternal {

// src: PC_PDB_2019 hkbInternal::UserData (a full userdata: header, then the payload)
struct UserData {
    uint64_t header[4];
    uint8_t data[1];
};

// src: PC_PDB_2019 hkbInternal::HksObject (one 16-byte script stack slot: type tag, value)
struct HksObject {
    uint32_t t;
    uint32_t pad04;
    void* v;
};

// src: PC_PDB_2019 hkbInternal::lua_State (script state: the API stack top/base are what the serializer walks)
struct lua_State {
    uint64_t pad00[9];
    HksObject* top;
    HksObject* base;
};

uint64_t hks_obj_objlen(lua_State* state, const HksObject* obj);
int hks_obj_getmetatable(lua_State* state, const HksObject* obj, HksObject* out);

// Length of the object on top of the API stack (0 when the stack is empty).
static inline uint64_t hks_objlen_top(lua_State* state) {
    const HksObject* o = state->top - 1;
    if (o < state->base) {
        return 0;
    }
    return hks_obj_objlen(state, o);
}

// Payload of the object on top of the API stack: a full userdata yields its payload (after the
// 0x20-byte header), a light userdata its pointer, anything else or an empty stack yields null.
// Q14: the empty stack leaves through its own return, the type arms through the one local.
static inline void* hks_touserdata_top(lua_State* state) {
    const HksObject* o = state->top - 1;
    if (o < state->base) {
        return 0;
    }
    uint32_t type = o->t & 0xf;
    void* data;
    if (type == 7) {
        data = static_cast<UserData*>(o->v)->data;
    } else if (type == 2) {
        data = o->v;
    } else {
        data = 0;
    }
    return data;
}

// Pushes the metatable of the object on top of the API stack; 1 when there was one, else 0.
static inline int hks_getmetatable_top(lua_State* state) {
    HksObject* top = state->top;
    const HksObject* o = top - 1;
    if (o >= state->base && hks_obj_getmetatable(state, o, top)) {
        state->top = top + 1;
        return 1;
    }
    return 0;
}

static inline void hks_pushnil(lua_State* state) {
    HksObject* slot = state->top;
    slot->t = 0;
    state->top = slot + 1;
}

namespace hks {

// src: PC_PDB_2019 hkbInternal::hks::Serializer
class Serializer {
private:
    void write(const void* data, uint64_t size);
    void persistTop();
    void persistUserdata();

    lua_State* m_state;
    void* m_reader;
    void* m_writer;
    void* m_readerData;
    void* m_writerData;
    uint64_t m_reference;
    const char* m_buffer;
    uint64_t m_bufferSize;
    uint64_t m_bufferPos;
};

// src: PC_PDB_2019 0x141a33d50
void Serializer::persistUserdata() {
    uint64_t size = hks_objlen_top(m_state);
    void* data = hks_touserdata_top(m_state);
    write(&size, sizeof(size));
    write(data, size);
    // Q14: the metatable is asked for with the state loaded before the call, the nil is pushed
    // with the state read again after it.
    if (!hks_getmetatable_top(m_state)) {
        hks_pushnil(m_state);
    }
    persistTop();
    m_state->top--;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Serializer_persistUserdata

// @f4 0x141a33e40
#pragma push_macro("LUA_ENVIRONINDEX")
#pragma push_macro("LUA_GLOBALSINDEX")
#pragma push_macro("LUA_REGISTRYINDEX")
namespace ns_hkbInternal_hks_Serializer_persistThread {
namespace hkbInternal
{
struct lua_State;
namespace hks
{
struct HksClosure;
class UpValue;
}
enum HksError
{
    HKS_NO_ERROR = 0,
    LUA_ERRSYNTAX = -4,
    LUA_ERRFILE = -5,
    LUA_ERRRUN = -100,
    LUA_ERRMEM = -200,
    LUA_ERRERR = -300,
    HKS_THROWING_ERROR = -500,
    HKS_GC_YIELD = 1,
};
struct hksInstruction
{
    unsigned int uiUnknown00;
};
union HksValue
{
    void* ptr;
    lua_State* thread;
    hks::HksClosure* closure;
};
struct HksObject
{
    unsigned int t;
    HksValue v;
};

int hksi_luaL_error(lua_State*, const char*, ...);
const char* hksi_hks_getname(lua_State*);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);

namespace hks
{
class InternString;
struct HashTable;
struct Method
{
    unsigned char unknown000[0x18];
    template <class T>
    struct Array
    {
        unsigned __int64 unknown000;
        T* m_data;
    };
    Array<const hksInstruction> instructions;
    unsigned char unknown028[0x20];
    void* m_debug;
};
class GenericChunkHeader
{
    unsigned __int64 m_flags;
};
class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};
struct HksClosure : public ChunkHeader
{
public:
    Method* m_method;
    HashTable* m_env;
    unsigned char m_mayHaveUpvalues;
    unsigned char unknown021[0x17];
    UpValue* m_upvalues[1];
};
class UpValue : public ChunkHeader
{
public:
    HksObject m_storage;
    HksObject* loc;
    UpValue* m_next;
};
struct HksGlobal
{
public:
    unsigned char unknown000[0x1c8];
    HksObject m_registry;
    unsigned char unknown1d8[0x5a8 - 0x1d8];
};
class CallStack
{
public:
    struct ActivationRecord
    {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        short m_tailCallDepth;
        short m_numVarargs;
        int m_numExpectedReturns;
    };
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;

    int getLevel() const { return static_cast<int>(m_current - m_records); }
    HksClosure* getLuaFunction(lua_State*, int) const; // hkbInternal::hks::CallStack::getLuaFunction
};
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;

    // Q14: model a counted pop using a local cursor. This updates the top once
    // and leaves the popped slots intact. Direct subtraction in the item loop
    // gives the same stack value but selects RAX instead of RCX twice.
    void pop(int count)
    {
        HksObject* cursor = top;
        for (int n = 0; n < count; ++n)
            --cursor;
        top = cursor;
    }
};
struct CallSite;

class Serializer
{
    lua_State* m_state;
    const char* (*m_reader)(lua_State*, void*, unsigned __int64*);
    int (*m_writer)(lua_State*, const void*, unsigned __int64, void*);
    void* m_readerData;
    void* m_writerData;
    unsigned __int64 m_reference;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_bufferPos;

    void write(const void*, unsigned __int64);
    void persistTop();
    void persistUpValue(UpValue*);
    void persistThread();
};
}

struct lua_State : hks::ChunkHeader
{
    enum Status
    {
        NEW = 1,
        RUNNING = 2,
        YIELDED = 3,
        DEAD_ERROR = 4,
    };
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue* pending;
    HksObject globals;
    HksObject m_cEnv;
    hks::CallSite* m_callsites;
    int m_numberOfCCalls;
    void* m_context;
    hks::InternString* m_name;
    lua_State* m_next;
    lua_State* m_nextStateStack;
    Status m_status;
    HksError m_error;
    unsigned char unknown0c8[0x20];
};

// @f4-second-body 0x141a56400
inline void lua_pushstring(lua_State* s, const char* str)
{
    if (str == 0)
    {
        HksObject* slot = s->m_apistack.top;
        slot->t = 0;
        s->m_apistack.top = slot + 1;
    }
    else
        hksi_lua_pushlstring(s, str, strlen(str));
}

// @f4-second-body 0x141a51320
inline void hksi_hks_obj_push(lua_State* s, const HksObject* value)
{
    HksObject* slot = s->m_apistack.top;
    *slot = *value;
    s->m_apistack.top = slot + 1;
}

#define LUA_REGISTRYINDEX (-10000)
#define LUA_ENVIRONINDEX (-10001)
#define LUA_GLOBALSINDEX (-10002)

// @f4-second-body 0x141a53f30
inline lua_State* hksi_lua_tothread(lua_State* s, int index)
{
    HksObject* o;
    if (index > LUA_REGISTRYINDEX)
    {
        if (index > 0)
        {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top)
                return 0;
        }
        else if (index < 0)
        {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base)
                return 0;
        }
        else
            return 0;
    }
    else if (index == LUA_REGISTRYINDEX)
        o = &s->m_global->m_registry;
    else if (index == LUA_GLOBALSINDEX)
        o = &s->globals;
    else if (index == LUA_ENVIRONINDEX)
    {
        void* env = s->m_apistack.base[-1].v.closure->m_env;
        o = &s->m_cEnv;
        s->m_cEnv.t = 5;
        s->m_cEnv.v.ptr = env;
    }
    else
    {
        const int upvalueIndex = LUA_GLOBALSINDEX - index - 1;
        hks::HksClosure* closure = s->m_apistack.base[-1].v.closure;
        o = reinterpret_cast<HksObject*>(closure) + upvalueIndex + 3;
    }
    lua_State* r;
    if ((o->t & 15) == 8)
        r = o->v.thread;
    else
        r = 0;
    return r;
}

// @f4-second-body 0x141a526e0
inline void hksi_lua_pop(lua_State* s, int count)
{
    s->m_apistack.top -= count;
}

// @f4-second-body 0x141a56110
inline void lua_pushlightuserdata(lua_State* s, void* p)
{
    HksObject* slot = s->m_apistack.top;
    slot->v.ptr = p;
    slot->t = 2;
    s->m_apistack.top = slot + 1;
}

// src: PC_PDB_2019 0x141a33e40
void hks::Serializer::persistThread()
{
    lua_State* s = m_state;
    lua_State* thread = hksi_lua_tothread(s, -1);
    if (thread == s)
        hksi_luaL_error(s, "Cannot save the current state");
    if (thread->m_status == lua_State::RUNNING)
        hksi_luaL_error(m_state, "Cannot save a running state");

    lua_pushstring(m_state, hksi_hks_getname(thread));
    persistTop();
    hksi_lua_pop(m_state, 1);

    write(&thread->m_status, 4);
    write(&thread->m_error, 4);
    write(&thread->m_numberOfCCalls, 4);

    const unsigned __int64 numStackItems = thread->m_apistack.top - thread->m_apistack.bottom;
    write(&numStackItems, 8);
    for (unsigned __int64 i = 0; i < numStackItems; ++i)
    {
        hksi_hks_obj_push(m_state, &thread->m_apistack.bottom[i]);
        persistTop();
        m_state->m_apistack.pop(1);
    }

    const int top = static_cast<int>(thread->m_apistack.top - thread->m_apistack.base);
    write(&top, 4);

    const int callstackSize = thread->m_callStack.getLevel() + 1;
    write(&callstackSize, 4);
    for (int i = 0; i <= thread->m_callStack.getLevel(); ++i)
    {
        CallStack::ActivationRecord* record = &thread->m_callStack.m_records[i];
        const hksInstruction* returnAddress = record->m_returnAddress;
        int offset;
        int base;
        if (returnAddress)
        {
            offset = static_cast<int>(returnAddress - thread->m_callStack.getLuaFunction(thread, i - 1)->m_method->instructions.m_data);
            base = static_cast<int>(record->m_base - thread->m_apistack.bottom); // Q14: keep the base calculation in both branches to preserve the instruction order.
        }
        else
        {
            offset = -1;
            base = static_cast<int>(record->m_base - thread->m_apistack.bottom);
        }
        int baseCopy = base; // Q14: write a copy so the computed base need not be address-taken.
        write(&baseCopy, 4);
        write(&offset, 4);
        write(&record->m_tailCallDepth, 2);
        write(&record->m_numVarargs, 2);
        write(&record->m_numExpectedReturns, 4);
    }

    const int fence = 0x11;
    write(&fence, 4);

    int numUpValues = 0;
    for (UpValue* uv = thread->pending; uv; uv = uv->m_next)
        ++numUpValues;
    write(&numUpValues, 4);
    for (UpValue* uv = thread->pending; uv; uv = uv->m_next)
    {
        persistUpValue(uv);
        lua_pushlightuserdata(m_state, reinterpret_cast<void*>(uv->loc - thread->m_apistack.bottom));
        persistTop();
        hksi_lua_pop(m_state, 1);
    }
    write(&fence, 4);
}
}
}   // namespace ns_hkbInternal_hks_Serializer_persistThread
#pragma pop_macro("LUA_ENVIRONINDEX")
#pragma pop_macro("LUA_GLOBALSINDEX")
#pragma pop_macro("LUA_REGISTRYINDEX")

// @f4 0x141a35040
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_StructInst {
// Note: Visitor virtual slots visit_children 10 and 21, target 78, pre 117 and post 156 have no PDB name; their types were inferred by elimination from the other 39-type sets. The code only calls slots 23, 62, 101 and 140, which carry PDB names.
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?visit_children@Visitor@hks@hkbInternal@@MEAAXPEAVStructInst@23@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct ResumeData_Userdata;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	class Visitor;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { struct lua_State; struct hksInstruction; }
namespace hkbInternal { namespace hks {
	struct ResumeData_Closure;
	struct ResumeData_CClosure;
	struct ResumeData_State;
	struct ResumeData_Table;
	struct WeakStack_Entry;
	struct cclosure;
	class GarbageCollector { public: struct ResumeStack; struct GreyStack; struct RemarkStack; struct WeakStack; };
	class CallStack { public: struct ActivationRecord; };
	struct HksClosure { struct MethodCache; };
	struct Method
	{
		struct DebugInfo;
		struct LocalInfo;
		template<class T> struct Array;
	};
	class Visitor
	{
	public:
		class Node;
		virtual void reset();
		virtual ~Visitor();
	protected:
		virtual void visit_children(lua_State *);
		virtual void visit_children(UpValue *);
		virtual void visit_children(InternString *);
		virtual void visit_children(HashTable *);
		virtual void visit_children(UserData *);
		virtual void visit_children(cclosure *);
		virtual void visit_children(HksClosure *);
		virtual void visit_children(Method *);
		virtual void visit_children(WeakStack_Entry *);
		virtual void visit_children(GarbageCollector::WeakStack &);
		virtual void visit_children(GarbageCollector::GreyStack &);
		virtual void visit_children(StructInst *);
		virtual void visit_children(HksGlobal *);
		virtual void visit_children(LuaPlus::LuaObject *);
		virtual void visit_children(MemoryManager &);
		virtual void visit_children(GarbageCollector &);
		virtual void visit_children(ApiStack &);
		virtual void visit_children(HksObject &);
		virtual void visit_children(StringTable &);
		virtual void visit_children(HksClosure::MethodCache &);
		virtual void visit_children(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void visit_children(Method::Array<HksObject> &);
		virtual void visit_children(Method::Array<Method *> &);
		virtual void visit_children(CallStack &);
		virtual void visit_children(CallStack::ActivationRecord &);
		virtual void visit_children(GarbageCollector::ResumeStack &);
		virtual void visit_children(ResumeData_Entry &);
		virtual void visit_children(ResumeData_State &);
		virtual void visit_children(ResumeData_CClosure &);
		virtual void visit_children(ResumeData_Closure &);
		virtual void visit_children(ResumeData_Table &);
		virtual void visit_children(ResumeData_Userdata &);
		virtual void visit_children(Method::DebugInfo *);
		virtual void visit_children(Method::Array<unsigned int> &);
		virtual void visit_children(Method::Array<InternString *> &);
		virtual void visit_children(Method::Array<Method::LocalInfo> &);
		virtual void visit_children(Method::LocalInfo &);
		virtual void visit_children(StructProto * &);
		virtual void visit_children(ProtoList &);
		virtual void target(LuaPlus::LuaObject *);
		virtual void target(StructProto * &);
		virtual void target(InternString *);
		virtual void target(HashTable *);
		virtual void target(StructInst *);
		virtual void target(UserData *);
		virtual void target(cclosure *);
		virtual void target(Method *);
		virtual void target(WeakStack_Entry *);
		virtual void target(lua_State *);
		virtual void target(GarbageCollector::WeakStack &);
		virtual void target(Method::LocalInfo &);
		virtual void target(HksGlobal *);
		virtual void target(UpValue *);
		virtual void target(Method::DebugInfo *);
		virtual void target(GarbageCollector &);
		virtual void target(ApiStack &);
		virtual void target(HksObject &);
		virtual void target(StringTable &);
		virtual void target(HksClosure::MethodCache &);
		virtual void target(Method::Array<Method *> &);
		virtual void target(CallStack::ActivationRecord &);
		virtual void target(Method::Array<HksObject> &);
		virtual void target(MemoryManager &);
		virtual void target(GarbageCollector::GreyStack &);
		virtual void target(CallStack &);
		virtual void target(ResumeData_Entry &);
		virtual void target(ResumeData_State &);
		virtual void target(GarbageCollector::ResumeStack &);
		virtual void target(ResumeData_Table &);
		virtual void target(ResumeData_CClosure &);
		virtual void target(ResumeData_Userdata &);
		virtual void target(HksClosure *);
		virtual void target(Method::Array<unsigned int> &);
		virtual void target(Method::Array<InternString *> &);
		virtual void target(Method::Array<Method::LocalInfo> &);
		virtual void target(ProtoList &);
		virtual void target(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void target(ResumeData_Closure &);
		virtual void pre(LuaPlus::LuaObject *);
		virtual void pre(StructProto * &);
		virtual void pre(InternString *);
		virtual void pre(HashTable *);
		virtual void pre(StructInst *);
		virtual void pre(UserData *);
		virtual void pre(cclosure *);
		virtual void pre(Method *);
		virtual void pre(WeakStack_Entry *);
		virtual void pre(lua_State *);
		virtual void pre(GarbageCollector::WeakStack &);
		virtual void pre(Method::LocalInfo &);
		virtual void pre(HksGlobal *);
		virtual void pre(UpValue *);
		virtual void pre(Method::DebugInfo *);
		virtual void pre(GarbageCollector &);
		virtual void pre(ApiStack &);
		virtual void pre(HksObject &);
		virtual void pre(StringTable &);
		virtual void pre(HksClosure::MethodCache &);
		virtual void pre(Method::Array<Method *> &);
		virtual void pre(CallStack::ActivationRecord &);
		virtual void pre(Method::Array<HksObject> &);
		virtual void pre(MemoryManager &);
		virtual void pre(GarbageCollector::GreyStack &);
		virtual void pre(CallStack &);
		virtual void pre(ResumeData_Entry &);
		virtual void pre(ResumeData_State &);
		virtual void pre(GarbageCollector::ResumeStack &);
		virtual void pre(ResumeData_Table &);
		virtual void pre(ResumeData_CClosure &);
		virtual void pre(ResumeData_Userdata &);
		virtual void pre(HksClosure *);
		virtual void pre(Method::Array<unsigned int> &);
		virtual void pre(Method::Array<InternString *> &);
		virtual void pre(Method::Array<Method::LocalInfo> &);
		virtual void pre(ProtoList &);
		virtual void pre(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void pre(ResumeData_Closure &);
		virtual void post(LuaPlus::LuaObject *);
		virtual void post(StructProto * &);
		virtual void post(InternString *);
		virtual void post(HashTable *);
		virtual void post(StructInst *);
		virtual void post(UserData *);
		virtual void post(cclosure *);
		virtual void post(Method *);
		virtual void post(WeakStack_Entry *);
		virtual void post(lua_State *);
		virtual void post(GarbageCollector::WeakStack &);
		virtual void post(Method::LocalInfo &);
		virtual void post(HksGlobal *);
		virtual void post(UpValue *);
		virtual void post(Method::DebugInfo *);
		virtual void post(GarbageCollector &);
		virtual void post(ApiStack &);
		virtual void post(HksObject &);
		virtual void post(StringTable &);
		virtual void post(HksClosure::MethodCache &);
		virtual void post(Method::Array<Method *> &);
		virtual void post(CallStack::ActivationRecord &);
		virtual void post(Method::Array<HksObject> &);
		virtual void post(MemoryManager &);
		virtual void post(GarbageCollector::GreyStack &);
		virtual void post(CallStack &);
		virtual void post(ResumeData_Entry &);
		virtual void post(ResumeData_State &);
		virtual void post(GarbageCollector::ResumeStack &);
		virtual void post(ResumeData_Table &);
		virtual void post(ResumeData_CClosure &);
		virtual void post(ResumeData_Userdata &);
		virtual void post(HksClosure *);
		virtual void post(Method::Array<unsigned int> &);
		virtual void post(Method::Array<InternString *> &);
		virtual void post(Method::Array<Method::LocalInfo> &);
		virtual void post(ProtoList &);
		virtual void post(Method::Array<hkbInternal::hksInstruction const > &);
		virtual void post(ResumeData_Closure &);
		template<class T> void visit_item(T* obj);
	public:
		hkbInternal::hks::Visitor::Node* visited;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	class InternString : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		unsigned __int64 m_lengthbits;
		unsigned int m_hash;
		char m_data[30];
	};
}}
namespace hkbInternal { namespace hks {
	enum StructSlotType {};
	class StructSlot
	{
	public:
		hkbInternal::hks::InternString* m_name;
		unsigned short m_protoIndex;
		unsigned char m_type;
		hkbInternal::hks::StructSlotType m_specialSlot;
		unsigned char m_slotIndex;
		unsigned char m_slotPosIndex;
	};
	class StructProto
	{
	public:
		unsigned __int64 m_slotsSize;
		int m_hasMeta;
		int m_hasBacking;
		int m_isForward;
		unsigned short m_protoIndex;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::hks::StructSlot m_slots[1];
	};
}}
namespace hkbInternal { namespace hks {
static inline HksObject getSlotValue(const StructInst* obj, const StructSlot& slot)
{
    unsigned __int64 pos = slot.m_slotPosIndex;
    unsigned __int64 lo = pos & 7;
    unsigned __int64 hi = pos & ~7ull;
    HksObject r;
    r.t = ((const unsigned char*)obj + lo)[0x10 + hi * 8] & 0xf;
    r.v.ptr = obj->m_slotStorage[pos].ptr;
    return r;
}
void Visitor::visit_children(StructInst* obj)
{
    const StructProto* proto = (const StructProto*)obj->m_slotStorage[1].ptr;
    for (unsigned __int64 i = 0; i < proto->m_slotsSize; ++i)
    {
        const StructSlot& slot = proto->m_slots[(unsigned char)i];
        if (slot.m_specialSlot == 0)
        {
            HksObject val = getSlotValue(obj, slot);
            if ((val.t & 0xf) != 0)
            {
                HksObject key;
                key.t = 4;
                key.v.str = slot.m_name;
                target(key); pre(key); visit_children(key); post(key);
                target(val); pre(val); visit_children(val); post(val);
            }
        }
    }
    if (proto->m_hasBacking)
    {
        HashTable* t = obj->m_slotStorage[3].table;
        if (t)
            visit_item(t);
    }
    if (proto->m_hasMeta)
    {
        void* m = obj->m_slotStorage[proto->m_slots[1].m_slotPosIndex].ptr;
        if (m)
        {
            if ((unsigned __int64)m & 1)
                visit_item((StructInst*)((unsigned __int64)m & ~1ull));
            else
                visit_item((HashTable*)m);
        }
    }
}
}}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_StructInst

// @f4 0x141a351d0
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_HksGlobal {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Visitor;
struct HksGlobal;

struct Visitor
{
    void visit_children(HksGlobal* obj);
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void* vf22(void*);
    virtual void* vf23(void*);
    virtual void vf24();
    virtual void* vf25(void*);
    virtual void* vf26(void*);
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void* vf41(void*);
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void* vf61(void*);
    virtual void* vf62(void*);
    virtual void vf63();
    virtual void* vf64(void*);
    virtual void* vf65(void*);
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void* vf80(void*);
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void* vf100(void*);
    virtual void* vf101(void*);
    virtual void vf102();
    virtual void* vf103(void*);
    virtual void* vf104(void*);
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void* vf119(void*);
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void* vf139(void*);
    virtual void* vf140(void*);
    virtual void vf141();
    virtual void* vf142(void*);
    virtual void* vf143(void*);
};

struct HksGlobal
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x14f];
    unsigned char m1a8; // +0x1a8
    uint8_t pad1a9[0x1f];
    unsigned char m1c8; // +0x1c8
    uint8_t pad1c9[0xf];
    unsigned char m1d8; // +0x1d8
    uint8_t pad1d9[0x9];
    unsigned short m1e2; // +0x1e2
    uint8_t pad1e4[0x4];
    void* m1e8; // +0x1e8
    uint8_t pad1f0[0x8];
    void* m1f8; // +0x1f8
    void* m200; // +0x200
    uint8_t pad208[0x380];
    void* m588; // +0x588
};

void* hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(Visitor*, void*);
void* hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData(Visitor*, void*);
void* hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(Visitor*, void*);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject(Visitor*, void*);

// src: PC_PDB_2019 0x141a351d0
void Visitor::visit_children(HksGlobal* obj)
{
    this->vf65(obj);
    this->vf104(obj);
    this->vf26(obj);
    this->vf143(obj);
    this->vf64(&obj->m58);
    this->vf103(&obj->m58);
    this->vf25(&obj->m58);
    this->vf142(&obj->m58);
    this->vf61(&obj->m1a8);
    this->vf100(&obj->m1a8);
    this->vf22(&obj->m1a8);
    this->vf139(&obj->m1a8);
    this->vf62(&obj->m1c8);
    this->vf101(&obj->m1c8);
    this->vf23(&obj->m1c8);
    this->vf140(&obj->m1c8);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData(this, obj->m1f8);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(this, obj->m200);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(this, obj->m1e8);
    if (obj->m1e2 > 0)
    {
        this->vf41(&obj->m1d8);
        this->vf80(&obj->m1d8);
        this->vf2(&obj->m1d8);
        this->vf119(&obj->m1d8);
    }
    hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject(this, obj->m588);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_HksGlobal

// @f4 0x141a353a0
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_LuaPlus_LuaObject {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62(void*);
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101(void*);
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(void*, void*);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject(void*, void*);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_LuaPlus_LuaObject(Object2* apArg1, Object* apArg2)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(apArg1, apArg2->m0);
    apArg1->vf62(&apArg2->m8);
    apArg1->vf101(&apArg2->m8);
    apArg1->vf23(&apArg2->m8);
    apArg1->vf140(&apArg2->m8);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject(apArg1, apArg2->m18);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject(apArg1, apArg2->m20);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a35430
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_MemoryManager {
namespace hkbInternal {
namespace hks {

class MemoryManager;

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(MemoryManager& obj);
};

}
}

// The base visitor does not descend into the memory manager.
// src: PC_PDB_2019 0x141a35430
void hkbInternal::hks::Visitor::visit_children(MemoryManager& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_MemoryManager

// @f4 0x141a35440
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_GarbageCollector {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_GarbageCollector(int64_t *argument1,int64_t argument2)
{
  hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x48)));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x1b0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x68));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x2e8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x68));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x78)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x68));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x420)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x68));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x228)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xa8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x360)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xa8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xf8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xa8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x498)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xa8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x220)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x78));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x358)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x78));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xf0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x78));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x490)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x78));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x1f0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xc0));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x328)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xc0));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xb8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xc0));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x460)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xc0));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x1f0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xe8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x328)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xe8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xb8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xe8));
                     ((Callback2V)(*(uint64_t *)(*argument1 + 0x460)))((uint64_t)(argument1), (uint64_t)(argument2 + 0xe8));
  return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_GarbageCollector

// @f4 0x141a355e0
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ApiStack {
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ApiStack(int64_t *argument1,int64_t *argument2)
{
  int64_t value1;

  value1 = argument2[3];
  if (value1 != *argument2) {
    do {
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x1f0)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x328)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0xb8)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x460)))((uint64_t)(argument1), (uint64_t)(value1));
      value1 = value1 + 0x10;
    } while (value1 != *argument2);
  }
  return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ApiStack

// @f4 0x141a35660
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_HksObject {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?visit_children@Visitor@hks@hkbInternal@@MEAAXAEAUHksObject@3@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	class Visitor;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class Visitor
	{
	public:
		class Node;
		virtual ~Visitor();
	protected:
		virtual void visit_children(hkbInternal::HksObject & obj);
		template<class T> void visit_item(T* obj);
	public:
		hkbInternal::hks::Visitor::Node* visited;
		hkbInternal::lua_State* m_state;
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
	struct cclosure : public hkbInternal::hks::ChunkHeader
	{
		void* m_function;
		hkbInternal::hks::HashTable* m_env;
		short m_numUpvalues;
		short m_flags;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::HksObject m_upvalues[1];
	};
}}
namespace hkbInternal { namespace hks {
	struct HksClosure : public hkbInternal::hks::ChunkHeader
	{
		struct MethodCache;
		struct MethodCache
		{
			const hkbInternal::HksObject* consts;
			const hkbInternal::hksInstruction* inst;
			unsigned short m_numRegisters;
			unsigned char m_flags;
			unsigned char num_params;
		};
		hkbInternal::hks::Method* m_method;
		hkbInternal::hks::HashTable* m_env;
		unsigned char m_mayHaveUpvalues;
		hkbInternal::hks::HksClosure::MethodCache m_cache;
		hkbInternal::hks::UpValue* m_upvalues[1];
	};
}}
namespace hkbInternal { namespace hks {
	struct UserData : public hkbInternal::hks::ChunkHeader
	{
		hkbInternal::hks::HashTable* m_env;
		hkbInternal::hks::Metatable* m_meta;
		char m_data[8];
	};
}}
namespace hkbInternal { namespace hks {
	struct HashTable : public hkbInternal::hks::ChunkHeader
	{
		class Node;
		hkbInternal::hks::Metatable* m_meta;
		unsigned int m_version;
		unsigned int m_mask;
		hkbInternal::hks::HashTable::Node* m_hashPart;
		hkbInternal::HksObject* m_arrayPart;
		unsigned int m_arraySize;
		hkbInternal::hks::HashTable::Node* m_freeNode;
		hkbInternal::hks::HashTable::Node* m_lastNode;
	};
}}
namespace hkbInternal { namespace hks {
	class StructInst : public hkbInternal::hks::ChunkHeader
	{
	public:
		hkbInternal::HksValue m_slotStorage[2];
	};
}}
namespace hkbInternal { namespace hks {
	class InternString : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		unsigned __int64 m_lengthbits;
		unsigned int m_hash;
		char m_data[30];
	};
}}
namespace hkbInternal { namespace hks {
void Visitor::visit_children(HksObject& obj)
{
    switch ((int)obj.t & 0xf)
    {
    case 4:
        visit_item(obj.v.str);
        break;
    case 5:
        visit_item(obj.v.table);
        break;
    case 12:
        visit_item(obj.v.tstruct);
        break;
    case 7:
        visit_item(obj.v.userData);
        break;
    case 8:
        visit_item(obj.v.thread);
        break;
    case 9:
        visit_item(obj.v.closure);
        break;
    case 10:
        visit_item(obj.v.cClosure);
        break;
    default:
        break;
    }
}
}}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_HksObject

// @f4 0x141a35700
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_StringTable {
struct InternString
{
    uint64_t dummy;
};

struct StringTable
{
    InternString** m_data;
    uint32_t m_count;
    uint32_t m_mask;
};

void hkbInternal_hks_Visitor_addToVisitedList(int64_t a1, uint64_t a2);
uint64_t hkbInternal_hks_Visitor_Node_contains(uint64_t* a1, uint64_t a2);

struct Node
{
    const void* obj;
    Node* left;
    Node* right;
};

struct Visitor
{
    void** vtbl;
    Node* visited;

    void visit_children(StringTable& obj) const;
};

void Visitor::visit_children(StringTable& obj) const
{
    for (uint32_t i = 0; i < obj.m_mask + 1; ++i)
    {
        if (obj.m_data[obj.m_mask & i] != 0)
        {
            InternString* s = obj.m_data[obj.m_mask & i];
            ((void (*)(const Visitor*, const void*))vtbl[0x268 / 8])(this, s);
            if (s != 0)
            {
                Node* node = visited;
                if (node != 0)
                {
                    const void* val = node->obj;
                    char found;
                    if (s < val && node->left != 0)
                    {
                        found = (char)hkbInternal_hks_Visitor_Node_contains((uint64_t*)node->left, (uint64_t)s);
                    }
                    else if (s > val && node->right != 0)
                    {
                        found = (char)hkbInternal_hks_Visitor_Node_contains((uint64_t*)node->right, (uint64_t)s);
                    }
                    else
                    {
                        found = (s == val);
                    }
                    if (found != 0)
                    {
                        continue;
                    }
                }
                hkbInternal_hks_Visitor_addToVisitedList((int64_t)this, (uint64_t)s);
                ((void (*)(const Visitor*, const void*))vtbl[0x3a0 / 8])(this, s);
                ((void (*)(const Visitor*, const void*))vtbl[0x130 / 8])(this, s);
                ((void (*)(const Visitor*, const void*))vtbl[0x4d8 / 8])(this, s);
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_StringTable

// @f4 0x141a35810
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_HksClosure_MethodCache {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::HksObject)
struct HksObject {
    uint8_t m_data[16];
};

namespace hks {

// src: PC_PDB_2019 (hkbInternal::hks::Method)
class Method {
public:
    // src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>), 16 bytes
    template <class T>
    class Array {
    public:
        uint8_t m_data[16];
    };
};

// src: PC_PDB_2019 (hkbInternal::hks::Visitor), 24 bytes
class Visitor {
protected:
    virtual void visit_children(Method::Array<hkbInternal::HksObject>& obj);
};

}
}

// The base visitor does not descend into arrays.
// src: PC_PDB_2019 0x141a35810
void hkbInternal::hks::Visitor::visit_children(hkbInternal::hks::Method::Array<hkbInternal::HksObject>& obj)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_HksClosure_MethodCache

// @f4 0x141a35820
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction {
namespace hkbInternal {

struct hksInstruction;

namespace hks {

struct Method {
    template <class T>
    struct Array;
};

struct Visitor {
    virtual void visit_children(Method::Array<const hkbInternal::hksInstruction>& obj);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a35820
void hkbInternal::hks::Visitor::visit_children(
    hkbInternal::hks::Method::Array<const hkbInternal::hksInstruction>&)
{
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction

// @f4 0x141a35830
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_hkbInternal_HksObject {
// src: PC_PDB_2019 0x141a35830
// hkbInternal::hks::Visitor::visit_children, virtual function slot 19.
// The default implementation visits nothing.

namespace hkbInternal {

struct HksObject;

namespace hks {

namespace Method {

// src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>, 16 bytes: size at +0, data at +8)
template <class T>
struct Array {
    unsigned int size;
    T* data;
};

} // namespace Method

class Visitor {
protected:
    virtual void visit_children(Method::Array<hkbInternal::HksObject>& obj);
};

void Visitor::visit_children(Method::Array<hkbInternal::HksObject>& obj) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_hkbInternal_HksObject

// @f4 0x141a35840
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_hkbInternal_hks_Method {
typedef uint64_t code_t(...);

void hkbInternal_hks_Visitor_addToVisitedList(int64_t a1, uint64_t a2);
uint64_t hkbInternal_hks_Visitor_Node_contains(uint64_t *a1, uint64_t a2);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_hkbInternal_hks_Method(int64_t *a1, uint32_t *a2)
{
    uint64_t u1;
    uint64_t *pu2;
    uint64_t u3;
    char c4;
    uint32_t u6;

    u6 = 0;
    if (*a2 <= u6)
    {
        return;
    }
    do
    {
        u1 = *(uint64_t *)(*(int64_t *)(a2 + 2) + (uint64_t)u6 * 8);
        (**(code_t **)(*a1 + 0x238))(a1, u1);
        if (u1 != 0)
        {
            pu2 = (uint64_t *)a1[1];
            if (pu2 != (uint64_t *)0x0)
            {
                u3 = *pu2;
                if ((u1 < u3) && (pu2[1] != 0))
                {
                    c4 = (char)(hkbInternal_hks_Visitor_Node_contains((uint64_t *)(pu2[1]), u1));
                }
                else if ((u1 > u3) && (pu2[2] != 0))
                {
                    c4 = (char)(hkbInternal_hks_Visitor_Node_contains((uint64_t *)(pu2[2]), u1));
                }
                else
                {
                    c4 = u1 == u3;
                }
                if (c4 != '\0')
                {
                    goto LAB;
                }
            }
            hkbInternal_hks_Visitor_addToVisitedList((int64_t)(a1), u1);
            (**(code_t **)(*a1 + 0x370))(a1, u1);
            (**(code_t **)(*a1 + 0x108))(a1, u1);
            (**(code_t **)(*a1 + 0x4a8))(a1, u1);
        }
LAB:
        ++u6;
    } while (u6 < *a2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_hkbInternal_hks_Method

// @f4 0x141a35930
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_CallStack {
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_CallStack(int64_t *argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 < argument2[2]) {
    do {
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x1b8)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x2f0)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x80)))((uint64_t)(argument1), (uint64_t)(value1));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x428)))((uint64_t)(argument1), (uint64_t)(value1));
      value1 = value1 + 0x18;
    } while (value1 < argument2[2]);
  }
  return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_CallStack

// @f4 0x141a359b0
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_CallStack_ActivationRecord {
namespace hkbInternal {
namespace hks {

struct CallStack {
    struct ActivationRecord {
        // src: PC_PDB_2019 0x141a359b0
    };
};

class Visitor {
public:
    virtual void visit_children(CallStack::ActivationRecord&);
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a359b0
void hkbInternal::hks::Visitor::visit_children(CallStack::ActivationRecord&) {}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_CallStack_ActivationRecord

// @f4 0x141a359c0
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_GarbageCollector_ResumeStack {
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_GarbageCollector_ResumeStack(int64_t *argument1,int64_t *argument2)
{
  int value1;
  int64_t value2;

  value1 = 0;
  if (0 < (int)argument2[1]) {
    do {
      value2 = (int64_t)value1 * 0x20 + *argument2;
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x1a8)))((uint64_t)(argument1), (uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x2e0)))((uint64_t)(argument1), (uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x70)))((uint64_t)(argument1), (uint64_t)(value2));
      ((Callback2V)(*(uint64_t *)(*argument1 + 0x418)))((uint64_t)(argument1), (uint64_t)(value2));
      value1 = value1 + 1;
    } while (value1 < (int)argument2[1]);
  }
  return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_GarbageCollector_ResumeStack

// @f4 0x141a35a50
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Entry {
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_CClosure(void* self);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Closure(void* self);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_State(void* self);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Table(void* self);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Userdata(void* self);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Entry(void* self, int* mode)
{
    switch (*mode)
    {
    case 5:  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Table(self); break;
    case 7:  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Userdata(self); break;
    case 8:  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_State(self); break;
    case 9:  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Closure(self); break;
    case 10: hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_CClosure(self); break;
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Entry

// @f4 0x141a35a90
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_State {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(void*, void*);
void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UpValue(void*, void*);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_State(void* apArg1, Object* apArg2)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State(apArg1, apArg2->m8);
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UpValue(apArg1, apArg2->m18);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_State

// @f4 0x141a35ad0
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Table {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(void*, void*);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Table(void* apArg1, Object* apArg2)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable(apArg1, apArg2->m8);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Table

// @f4 0x141a35ae0
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Closure {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure(void*, void*);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Closure(void* apArg1, Object* apArg2)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure(apArg1, apArg2->m8);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Closure

// @f4 0x141a35af0
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_CClosure {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_cclosure(void*, void*);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_CClosure(void* apArg1, Object* apArg2)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_cclosure(apArg1, apArg2->m8);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_CClosure

// @f4 0x141a35b00
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Userdata {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData(void*, void*);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Userdata(void* apArg1, Object* apArg2)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData(apArg1, apArg2->m8);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ResumeData_Userdata

// @f4 0x141a35b10
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_DebugInfo {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_DebugInfo(int64_t *argument1,int64_t argument2)
{
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x170)))((uint64_t)(argument1), (uint64_t)(argument2 + 8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x2a8)))((uint64_t)(argument1), (uint64_t)(argument2 + 8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x38)))((uint64_t)(argument1), (uint64_t)(argument2 + 8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x3e0)))((uint64_t)(argument1), (uint64_t)(argument2 + 8));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x168)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x2a0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x30)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x3d8)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x18));
  hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x28)));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x160)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x38));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x298)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x38));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x28)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x38));
                     ((Callback2V)(*(uint64_t *)(*argument1 + 0x3d0)))((uint64_t)(argument1), (uint64_t)(argument2 + 0x38));
  return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_DebugInfo

// @f4 0x141a35c00
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_u_int {
// src: PC_PDB_2019 0x141a35c00
// hkbInternal::hks::Visitor::visit_children, virtual function slot 7.
// The default implementation visits nothing.

namespace hkbInternal {

namespace hks {

namespace Method {

// src: PC_PDB_2019 (hkbInternal::hks::Method::Array<T>, 16 bytes: size at +0, data at +8)
template <class T>
struct Array {
    unsigned int size;
    T* data;
};

} // namespace Method

class Visitor {
protected:
    virtual void visit_children(Method::Array<unsigned int>& obj);
};

void Visitor::visit_children(Method::Array<unsigned int>& obj) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_u_int

// @f4 0x141a35c10
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString {
typedef uint64_t code_t(...);

void hkbInternal_hks_Visitor_addToVisitedList(int64_t a1, uint64_t a2);
uint64_t hkbInternal_hks_Visitor_Node_contains(uint64_t *a1, uint64_t a2);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString(int64_t *a1, uint32_t *a2)
{
    uint64_t u1;
    uint64_t *pu2;
    uint64_t u3;
    char c4;
    uint32_t u6;

    u6 = 0;
    if (*a2 <= u6)
    {
        return;
    }
    do
    {
        u1 = *(uint64_t *)(*(int64_t *)(a2 + 2) + (uint64_t)u6 * 8);
        (**(code_t **)(*a1 + 0x268))(a1, u1);
        if (u1 != 0)
        {
            pu2 = (uint64_t *)a1[1];
            if (pu2 != (uint64_t *)0x0)
            {
                u3 = *pu2;
                if ((u1 < u3) && (pu2[1] != 0))
                {
                    c4 = (char)(hkbInternal_hks_Visitor_Node_contains((uint64_t *)(pu2[1]), u1));
                }
                else if ((u1 > u3) && (pu2[2] != 0))
                {
                    c4 = (char)(hkbInternal_hks_Visitor_Node_contains((uint64_t *)(pu2[2]), u1));
                }
                else
                {
                    c4 = u1 == u3;
                }
                if (c4 != '\0')
                {
                    goto LAB;
                }
            }
            hkbInternal_hks_Visitor_addToVisitedList((int64_t)(a1), u1);
            (**(code_t **)(*a1 + 0x3a0))(a1, u1);
            (**(code_t **)(*a1 + 0x130))(a1, u1);
            (**(code_t **)(*a1 + 0x4d8))(a1, u1);
        }
LAB:
        ++u6;
    } while (u6 < *a2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString

// @f4 0x141a35d00
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbScriptInternal {
struct ItemList {
    uint32_t count;
    uint32_t unk04;
    void* items;
};

struct Processor {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* item);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158(void* item);
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290(void* item);
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8(void* item);
};

void hkbInternal_hks_Visitor_visit_children_hkbScriptInternal(Processor* processor, ItemList* list)
{
    for (uint32_t i = 0; i < list->count; ++i) {
        void* item = (uint8_t*)list->items + ((uint64_t)i << 4);
        processor->unk158(item);
        processor->unk290(item);
        processor->unk20(item);
        processor->unk3c8(item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbScriptInternal

// @f4 0x141a35d90
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_LocalInfo {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString(void*, void*);

void hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_LocalInfo(void* apArg1, Object* apArg2)
{
    hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString(apArg1, apArg2->m0);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_Method_LocalInfo

// @f4 0x141a35da0
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_StructProto {
namespace hkbInternal {
namespace hks {

class InternString;
struct lua_State;

struct StructSlot {
    InternString* m_object;
    unsigned __int64 m_pad[2];
};

class StructProto {
public:
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
};

class Visitor {
public:
    struct Node {
        void* m_value;
        Node* m_left;
        Node* m_right;
        bool contains(const void* key);
    };

    static bool containsNode(const Node* node, const void* key) {
        if (reinterpret_cast<uintptr_t>(key) < reinterpret_cast<uintptr_t>(node->m_value) && node->m_left)
            return node->m_left->contains(key);
        if (reinterpret_cast<uintptr_t>(key) > reinterpret_cast<uintptr_t>(node->m_value) && node->m_right)
            return node->m_right->contains(key);
        return key == node->m_value;
    }

    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void vf3() = 0;
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void slot38(const void* key) = 0;  // 0x130
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void vf42() = 0;
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58() = 0;
    virtual void vf59() = 0;
    virtual void vf60() = 0;
    virtual void vf61() = 0;
    virtual void vf62() = 0;
    virtual void vf63() = 0;
    virtual void vf64() = 0;
    virtual void vf65() = 0;
    virtual void vf66() = 0;
    virtual void vf67() = 0;
    virtual void vf68() = 0;
    virtual void vf69() = 0;
    virtual void vf70() = 0;
    virtual void vf71() = 0;
    virtual void vf72() = 0;
    virtual void vf73() = 0;
    virtual void vf74() = 0;
    virtual void vf75() = 0;
    virtual void vf76() = 0;
    virtual void slot77(const void* key) = 0;  // 0x268
    virtual void vf78() = 0;
    virtual void vf79() = 0;
    virtual void vf80() = 0;
    virtual void vf81() = 0;
    virtual void vf82() = 0;
    virtual void vf83() = 0;
    virtual void vf84() = 0;
    virtual void vf85() = 0;
    virtual void vf86() = 0;
    virtual void vf87() = 0;
    virtual void vf88() = 0;
    virtual void vf89() = 0;
    virtual void vf90() = 0;
    virtual void vf91() = 0;
    virtual void vf92() = 0;
    virtual void vf93() = 0;
    virtual void vf94() = 0;
    virtual void vf95() = 0;
    virtual void vf96() = 0;
    virtual void vf97() = 0;
    virtual void vf98() = 0;
    virtual void vf99() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void slot116(const void* key) = 0; // 0x3a0
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void vf120() = 0;
    virtual void vf121() = 0;
    virtual void vf122() = 0;
    virtual void vf123() = 0;
    virtual void vf124() = 0;
    virtual void vf125() = 0;
    virtual void vf126() = 0;
    virtual void vf127() = 0;
    virtual void vf128() = 0;
    virtual void vf129() = 0;
    virtual void vf130() = 0;
    virtual void vf131() = 0;
    virtual void vf132() = 0;
    virtual void vf133() = 0;
    virtual void vf134() = 0;
    virtual void vf135() = 0;
    virtual void vf136() = 0;
    virtual void vf137() = 0;
    virtual void vf138() = 0;
    virtual void vf139() = 0;
    virtual void vf140() = 0;
    virtual void vf141() = 0;
    virtual void vf142() = 0;
    virtual void vf143() = 0;
    virtual void vf144() = 0;
    virtual void vf145() = 0;
    virtual void vf146() = 0;
    virtual void vf147() = 0;
    virtual void vf148() = 0;
    virtual void vf149() = 0;
    virtual void vf150() = 0;
    virtual void vf151() = 0;
    virtual void vf152() = 0;
    virtual void vf153() = 0;
    virtual void vf154() = 0;
    virtual void slot155(const void* key) = 0; // 0x4d8

protected:
    virtual void visit_children(StructProto*& obj);

    template <class T>
    void visit_item(T* item) {
        slot77(item);
        if (!item) return;
        if (visited && containsNode(visited, item)) return;
        addToVisitedList(item);
        slot116(item);
        slot38(item);
        slot155(item);
    }

    void addToVisitedList(const void* key);
    Node* visited;      // +8
    lua_State* m_state; // +16
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a35da0
void hkbInternal::hks::Visitor::visit_children(hkbInternal::hks::StructProto*& obj) {
    visit_item(obj->m_name);
    for (unsigned __int64 i = 0; i < obj->m_slotsSize; ++i) {
        visit_item(obj->m_slots[(unsigned char)i].m_object);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_StructProto

// @f4 0x141a35eb0
namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ProtoList {
namespace hkbInternal {
namespace hks {

struct StructProto;
struct lua_State;

struct ProtoList {
    StructProto** m_protoList;
    unsigned short m_protoSize;
    unsigned short m_protoAllocSize;
};

class Visitor {
public:
    struct Node {
        void* m_value;
        Node* m_left;
        Node* m_right;
        bool contains(const void* key);
    };

    static bool containsNode(const Node* node, const void* key) {
        if (reinterpret_cast<uintptr_t>(key) < reinterpret_cast<uintptr_t>(node->m_value) && node->m_left)
            return node->m_left->contains(key);
        if (reinterpret_cast<uintptr_t>(key) > reinterpret_cast<uintptr_t>(node->m_value) && node->m_right)
            return node->m_right->contains(key);
        return key == node->m_value;
    }

    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void slot3(void** item) = 0;  // 0x18
    virtual void vf4() = 0;
    virtual void vf5() = 0;
    virtual void vf6() = 0;
    virtual void vf7() = 0;
    virtual void vf8() = 0;
    virtual void vf9() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual void vf15() = 0;
    virtual void vf16() = 0;
    virtual void vf17() = 0;
    virtual void vf18() = 0;
    virtual void vf19() = 0;
    virtual void vf20() = 0;
    virtual void vf21() = 0;
    virtual void vf22() = 0;
    virtual void vf23() = 0;
    virtual void vf24() = 0;
    virtual void vf25() = 0;
    virtual void vf26() = 0;
    virtual void vf27() = 0;
    virtual void vf28() = 0;
    virtual void vf29() = 0;
    virtual void vf30() = 0;
    virtual void vf31() = 0;
    virtual void vf32() = 0;
    virtual void vf33() = 0;
    virtual void vf34() = 0;
    virtual void vf35() = 0;
    virtual void vf36() = 0;
    virtual void vf37() = 0;
    virtual void vf38() = 0;
    virtual void vf39() = 0;
    virtual void vf40() = 0;
    virtual void vf41() = 0;
    virtual void slot42(void** item) = 0;  // 0x150
    virtual void vf43() = 0;
    virtual void vf44() = 0;
    virtual void vf45() = 0;
    virtual void vf46() = 0;
    virtual void vf47() = 0;
    virtual void vf48() = 0;
    virtual void vf49() = 0;
    virtual void vf50() = 0;
    virtual void vf51() = 0;
    virtual void vf52() = 0;
    virtual void vf53() = 0;
    virtual void vf54() = 0;
    virtual void vf55() = 0;
    virtual void vf56() = 0;
    virtual void vf57() = 0;
    virtual void vf58() = 0;
    virtual void vf59() = 0;
    virtual void vf60() = 0;
    virtual void vf61() = 0;
    virtual void vf62() = 0;
    virtual void vf63() = 0;
    virtual void vf64() = 0;
    virtual void vf65() = 0;
    virtual void vf66() = 0;
    virtual void vf67() = 0;
    virtual void vf68() = 0;
    virtual void vf69() = 0;
    virtual void vf70() = 0;
    virtual void vf71() = 0;
    virtual void vf72() = 0;
    virtual void vf73() = 0;
    virtual void vf74() = 0;
    virtual void vf75() = 0;
    virtual void vf76() = 0;
    virtual void vf77() = 0;
    virtual void vf78() = 0;
    virtual void vf79() = 0;
    virtual void vf80() = 0;
    virtual void slot81(void** item) = 0;  // 0x288
    virtual void vf82() = 0;
    virtual void vf83() = 0;
    virtual void vf84() = 0;
    virtual void vf85() = 0;
    virtual void vf86() = 0;
    virtual void vf87() = 0;
    virtual void vf88() = 0;
    virtual void vf89() = 0;
    virtual void vf90() = 0;
    virtual void vf91() = 0;
    virtual void vf92() = 0;
    virtual void vf93() = 0;
    virtual void vf94() = 0;
    virtual void vf95() = 0;
    virtual void vf96() = 0;
    virtual void vf97() = 0;
    virtual void vf98() = 0;
    virtual void vf99() = 0;
    virtual void vf100() = 0;
    virtual void vf101() = 0;
    virtual void vf102() = 0;
    virtual void vf103() = 0;
    virtual void vf104() = 0;
    virtual void vf105() = 0;
    virtual void vf106() = 0;
    virtual void vf107() = 0;
    virtual void vf108() = 0;
    virtual void vf109() = 0;
    virtual void vf110() = 0;
    virtual void vf111() = 0;
    virtual void vf112() = 0;
    virtual void vf113() = 0;
    virtual void vf114() = 0;
    virtual void vf115() = 0;
    virtual void vf116() = 0;
    virtual void vf117() = 0;
    virtual void vf118() = 0;
    virtual void vf119() = 0;
    virtual void slot120(void** item) = 0;  // 0x3c0

protected:
    virtual void visit_children(ProtoList& obj);

    void visit_item(void** pitem) {
        slot42(pitem);
        void* item = *pitem;
        if (!item) return;
        if (visited && containsNode(visited, item)) return;
        addToVisitedList(item);
        slot81(pitem);
        slot3(pitem);
        slot120(pitem);
    }

    void addToVisitedList(const void* key);
    Node* visited;      // +8
    lua_State* m_state; // +16
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a35eb0
void hkbInternal::hks::Visitor::visit_children(hkbInternal::hks::ProtoList& obj) {
    for (uint64_t i = 0; i < obj.m_protoSize; ++i) {
        void* item = obj.m_protoList[i];
        visit_item(&item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_children_hkbInternal_hks_ProtoList

// @f4 0x141a36070
namespace ns_hkbInternal_hks_HeapVisualizer_dtor {
extern uint8_t hkbInternal_hks_Visitor_vftable[];
extern uint8_t hkbInternal_hks_HeapVisualizer_vftable[];
extern void hkbInternal_hksf_fclose(uint64_t, uint8_t);
extern void hkbInternal_hks_Visitor_reset(uint64_t);
extern void hkbInternal_hks_HeapVisualizer_write(uint64_t, uint64_t);

void hkbInternal_hks_HeapVisualizer_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(hkbInternal_hks_HeapVisualizer_vftable);
  hkbInternal_hks_HeapVisualizer_write((uint64_t)(argument1), (uint64_t)("</havokscriptheap>\n"));
  hkbInternal_hksf_fclose((uint64_t)(argument1[3]), (uint8_t)(1));
  *argument1 = reinterpret_cast<uint64_t>(hkbInternal_hks_Visitor_vftable);
  hkbInternal_hks_Visitor_reset((uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_dtor

// @f4 0x141a360c0
namespace ns_hkbInternal_hks_HeapVisualizer_pre_hkbInternal_lua_State {
namespace hkbInternal
{
	struct HksObject
	{
		unsigned int t;
		unsigned int pad04;
		void* ptr;
	};

	// Whether a value is a garbage-collected object (no symbol yet).
	bool hkbInternal_hks_heavy(const HksObject* apObject);

	struct HksGlobal
	{
		unsigned char pad00[0x1d0];
		void* m_registry;
	};

	struct lua_State
	{
		unsigned char pad00[0x10];
		HksGlobal* m_global;
		unsigned char pad18[0x48 - 0x18];
		HksObject* m_top;
		unsigned char pad50[0x60 - 0x50];
		HksObject* m_base;
		unsigned char pad68[0x78 - 0x68];
		void* m_globalTable;
	};

	const char* hksi_hks_getname(lua_State* s);

	namespace hks
	{
		class HeapVisualizer
		{
		public:
			virtual void pre(lua_State* obj);

		private:
			void print_object_start(void* apObject, const char* apType);
			void write(const char* apFormat, ...);
			void print_link(void* apTarget, const char* apName);
			void print_field_link(int aiIndex, void* apTarget, bool abWeak);
		};
	}
}

// src: PC_PDB_2019 0x141a360c0
void hkbInternal::hks::HeapVisualizer::pre(lua_State* obj)
{
	print_object_start(obj, "lua_State");
	write("\t\t<name>%s</name>\n", hksi_hks_getname(obj));
	print_link(obj->m_global->m_registry, "Registry");
	print_link(obj->m_globalTable, "Global Table");
	int index = 1;
	for (HksObject* slot = obj->m_base; slot < obj->m_top; ++slot)
	{
		if (hkbInternal_hks_heavy(slot))
		{
			print_field_link(index, slot->ptr, false);
			++index;
		}
	}
	write("\t</object>\n");
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_pre_hkbInternal_lua_State

// @f4 0x141a36350
namespace ns_hkbInternal_hks_HeapVisualizer_pre_hkbInternal_hks_UserData {
// src: PC_PDB_2019 0x141a36350
extern const char string_1804[];
extern const char string_1803[];
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
class ChunkHeader { public: unsigned long long m_bits; void* m_next; };
class HashTable;
struct UserData : ChunkHeader { HashTable* m_env; };
}
struct lua_State { char pad[0x70]; HksObject globals; };
namespace hks {
class HeapVisualizer {
public:
  char pad[0x18]; void* m_file; lua_State* m_root;
  friend void hkbInternal_hks_HeapVisualizer_pre_hkbInternal_hks_UserData(HeapVisualizer* self, UserData* obj);
private:
  void print_object_start(void* p, const char* name);
  void write(const char* fmt, ...);
  void print_link(void* p, const char* name);
};
void hkbInternal_hks_HeapVisualizer_pre_hkbInternal_hks_UserData(HeapVisualizer* self, UserData* obj)
{
  self->print_object_start(obj, "UserData");
  self->write(string_1804, (obj->m_bits >> 10) - 0x20);
  HashTable* env = obj->m_env;
  if (env != (HashTable*)self->m_root->globals.v)
    self->print_link(env, "environment");
  self->write(string_1803);
}
}
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_pre_hkbInternal_hks_UserData

// @f4 0x141a363d0
namespace ns_hkbInternal_hks_HeapVisualizer_pre_hkbInternal_hks_cclosure {
extern unsigned char string_1803[];
extern unsigned char string_1805[];
extern unsigned char string_1806[];
extern unsigned char string_1807[];
void hkbInternal_hks_HeapVisualizer_write(__int64, __int64);
void hkbInternal_hks_HeapVisualizer_write(__int64, __int64, int);
void hkbInternal_hks_HeapVisualizer_print_object_start(__int64, __int64, __int64);
void hkbInternal_hks_HeapVisualizer_print_field_link(__int64, int, __int64, int);
void hkbInternal_hks_HeapVisualizer_print_link(__int64, __int64, __int64);
unsigned char hkbInternal_hks_heavy(__int64);

void hkbInternal_hks_HeapVisualizer_pre_hkbInternal_hks_cclosure(__int64 obj, __int64 obj2)
{
    __int64 cursor;
    unsigned int value;
    hkbInternal_hks_HeapVisualizer_print_object_start(obj, obj2, (__int64)string_1806);
    hkbInternal_hks_HeapVisualizer_write(obj, (__int64)string_1807, (int)(unsigned int)*(short*)((char*)obj2 + 0x20));
    unsigned int index = 0;
    if ((short)(unsigned short)index < (short)*(unsigned short*)((char*)obj2 + 0x20)) {
        cursor = obj2 + 48;
        do {
            if (cursor != 0) {
                if (hkbInternal_hks_heavy(cursor) != 0) {
                    hkbInternal_hks_HeapVisualizer_print_field_link(obj, index + 1, *(__int64*)((char*)cursor + 8), 0);
                }
            }
            value = *(short*)((char*)obj2 + 0x20);
            ++index;
            cursor += 16;
        } while ((int)index < (int)value);
    }
    __int64 value2 = *(__int64*)((char*)obj2 + 0x18);
    if (value2 != *(__int64*)((char*)*(__int64*)((char*)obj + 0x20) + 0x78)) {
        hkbInternal_hks_HeapVisualizer_print_link(obj, value2, (__int64)string_1805);
    }
    hkbInternal_hks_HeapVisualizer_write(obj, (__int64)string_1803);
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_pre_hkbInternal_hks_cclosure

// @f4 0x141a36570
namespace ns_hkbInternal_hks_HeapVisualizer_pre_hkbInternal_hks_Method {
namespace hkbInternal {
namespace hks {
class HeapVisualizer;
struct Method;
}
}
namespace hkbInternal {
namespace hks {
class HeapVisualizer {
protected:
    virtual void pre(hkbInternal::hks::Method * obj);
private:
    void write(char const *, ...);
    void print_object_start(void *, char const *);
    void print_field_link(int, void *, bool);
    void print_label(char const *);
};
}
}

// src: PC_PDB_2019 0x141a36570
void hkbInternal::hks::HeapVisualizer::pre(hkbInternal::hks::Method * obj)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)obj;
    int64_t v1;
    uint32_t v2;
    char *v3;
    char *v5;

    ((hkbInternal::hks::HeapVisualizer *)(self))->print_object_start((void *)(a1), (char const *)("Method"));
    v1 = *(int64_t *)(a1 + 0x48);
    v5 = "unnamed";
    v3 = "unknown";
    if (v1 != 0) {
        v5 = (char *)(*(int64_t *)(v1 + 0x30) + 0x14);
        v3 = (char *)(*(int64_t *)(v1 + 0x28) + 0x14);
    }
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("\t\t<name>%s</name>\n"), v5);
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("\t\t<source>"));
    ((hkbInternal::hks::HeapVisualizer *)(self))->print_label((char const *)(v3));
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("</source>\n"));
    for (v2 = 0; v2 < *(uint32_t *)(a1 + 0x38); v2 = v2 + 1) {
        ((hkbInternal::hks::HeapVisualizer *)(self))->print_field_link((int)(uint64_t)v2 + 3, (void *)(*(uint8_t **)(*(int64_t *)(a1 + 0x40) + (uint64_t)v2 * 8)), false);
    }
    ((hkbInternal::hks::HeapVisualizer *)(self))->write((char const *)("\t</object>\n"));
    return;
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_pre_hkbInternal_hks_Method

// @f4 0x141a36650
namespace ns_hkbInternal_hks_HeapVisualizer_write {
namespace hkbInternal
{
    struct HksFile;
    struct lua_State;

    int hksf_vfprint(HksFile* file, const char* fmt, char* args);

    namespace hks
    {
        class Visitor
        {
        public:
            void* unk00[3];
        };

        class HeapVisualizer : public Visitor
        {
        public:
            HksFile* m_file;
            lua_State* m_root;

        private:
            void write(const char* fmt, ...);
        };

        // src: PC_PDB_2019 0x141a36650
        void HeapVisualizer::write(const char* fmt, ...)
        {
            va_list args;
            va_start(args, fmt);
            hksf_vfprint(m_file, fmt, args);
            va_end(args);
        }
    }
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_write

// @f4 0x141a36680
namespace ns_hkbInternal_hks_HeapVisualizer_print_object_start {
void hkbInternal_hks_HeapVisualizer_write(void*, const char*, void*, void*);

void hkbInternal_hks_HeapVisualizer_print_object_start(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hks_HeapVisualizer_write(apArg1, "\011<object address=\"%p\" type=\"%s\" >\012", apArg2, apArg3);
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_print_object_start

// @f4 0x141a366a0
namespace ns_hkbInternal_hks_HeapVisualizer_print_field_link {
extern const char string_1800[];

void hkbInternal_hks_HeapVisualizer_write(void* context, const char* format, int value, void* arg, const char* boolText);

void hkbInternal_hks_HeapVisualizer_print_field_link(void* context, int value, void* arg, bool flag)
{
    const char* boolText = flag ? "true" : "false";
    hkbInternal_hks_HeapVisualizer_write(context, string_1800, value, arg, boolText);
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_print_field_link

// @f4 0x141a366e0
namespace ns_hkbInternal_hks_HeapVisualizer_print_link {
void hkbInternal_hks_HeapVisualizer_write(void*, const char*, void*, void*);

void hkbInternal_hks_HeapVisualizer_print_link(void* apArg1, void* apArg2, void* apArg3)
{
    hkbInternal_hks_HeapVisualizer_write(apArg1, "\011\011<link destination=\"%p\" label=\"%s\" />\012", apArg2, apArg3);
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_print_link

// @f4 0x141a36700
namespace ns_hkbInternal_hks_HeapVisualizer_print_label {
extern void hkbInternal_hks_fillInShortSource(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_hks_HeapVisualizer_write(uint64_t, uint64_t);

void hkbInternal_hks_HeapVisualizer_print_label(uint64_t argument1,uint64_t argument2)
{
  uint8_t buffer208 [512];

  hkbInternal_hks_fillInShortSource((uint64_t)(buffer208), (uint64_t)(0x200), (uint64_t)(argument2));
  hkbInternal_hks_HeapVisualizer_write((uint64_t)(argument1), (uint64_t)(buffer208));
  return;
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_print_label

// @f4 0x141a36740
namespace ns_hkbInternal_hks_heavy {
bool hkbInternal_hks_heavy(const uint32_t& value)
{
    uint32_t masked = value & 0xf;
    if (masked - 4 <= 6 || masked == 0xc)
        return true;
    return false;
}
}   // namespace ns_hkbInternal_hks_heavy

// @f4 0x141a368f0
namespace ns_hkbInternal_hks_obj_rawsetslot_assignment_1 {
namespace hkbInternal {

struct HksValue
{
    union {
        float n;
        void* p;
    };
};

struct HksObject
{
    uint32_t t;
    HksValue v;
};

struct lua_State;

namespace hks {

class GenericChunkHeader { public: void* a; void* b; };
struct ChunkHeader : GenericChunkHeader {};

struct GarbageCollector
{
    void writeBarrier(const GenericChunkHeader* chunk, const HksObject* obj);
    bool isMarking() const { return m_state == 1; }
    char pad[0x60];
    unsigned int m_state;
};

struct HksGlobal
{
    char pad[0x58];
    GarbageCollector m_collector;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
};

namespace hks {

struct StructProto
{
    char pad[0x14];
    unsigned short id;
};

struct StructObj
{
    char pad[0x18];
    StructProto* proto;
};

class StructSlot
{
public:
    char pad[8];
    unsigned short protoId;
    unsigned char type;
    char pad2[13];
};

struct StructLayout
{
    char header[0x20];
    StructSlot slots[1];
};

struct StructInst : ChunkHeader
{
    void* firstValue;
    StructLayout* layout;
};

namespace StructUtil
{
    void throwTypeError(lua_State* s, const StructSlot* slot, const HksObject* value, const char* fmt, ...);
}

}


template <int N>
void _hks_obj_rawsetslot_assignment(lua_State* s, hks::StructInst* st, const HksObject* value, unsigned int slotIndex, unsigned int slotName, unsigned int slotPosIndex);

// src: PC_PDB_2019 0x141a368f0
template <>
void _hks_obj_rawsetslot_assignment<1>(lua_State* s, hks::StructInst* st, const HksObject* value, unsigned int slotIndex, unsigned int slotName, unsigned int slotPosIndex)
{
    const hks::StructSlot* slot = &st->layout->slots[slotIndex];
    unsigned int valueType = value->t & 0xf;
    if (valueType != 0)
    {
        unsigned char slotType = slot->type;
        if (slotType != 0 &&
            (valueType != slotType ||
             (slotType == 0xc && ((const hks::StructObj*)value->v.p)->proto->id != slot->protoId)))
            hks::StructUtil::throwTypeError(s, slot, value, "Assignment check in hks_rawsetslot failed:");
    }
    size_t pos = slotPosIndex;
    unsigned char* tags = (unsigned char*)&st->firstValue + (pos & 7) + (pos & ~(size_t)7) * 8;
    tags[0] = (unsigned char)(value->t & 0xf);
    (&st->firstValue)[pos] = value->v.p;
    hks::GarbageCollector* gc = &s->m_global->m_collector;
    if (gc->isMarking())
        gc->writeBarrier(st, value);
}

}
}   // namespace ns_hkbInternal_hks_obj_rawsetslot_assignment_1

// @f4 0x141a369c0
namespace ns_hkbInternal_hks_obj_rawsetslot_assignment_0 {
extern void hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_2(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_obj_rawsetslot_assignment_0(uint64_t argument1,int64_t argument2,uint32_t *argument3,uint64_t argument4, uint64_t argument5,uint32_t argument6)
{
  int64_t value1;
  uint8_t value2;

  value1 = *(int64_t *)(argument2 + 0x18) + 0x20 + (argument4 & 0xffffffff) * 0x18;
  if ((((*argument3 & 0xf) != 0) && (value2 = *(uint8_t *)(value1 + 10), value2 != 0)) &&
     (((*argument3 & 0xf) != (uint32_t)value2 ||
      ((value2 == 0xc &&
       (*(short *)(*(int64_t *)(*(int64_t *)(argument3 + 2) + 0x18) + 0x14) != *(short *)(value1 + 8)
       )))))) {
    hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal_2((uint64_t)(argument1), (uint64_t)(value1), (uint64_t)(argument3), (uint64_t)("Assignment check in hks_rawsetslot failed:"));
  }
  *(uint8_t *)((uint64_t)(argument6 & 7) + argument2 + 0x10 +
           ((uint64_t)argument6 & 0xfffffffffffffff8) * 8) = (uint8_t)*argument3 & 0xf;
  *(uint64_t *)(argument2 + 0x10 + (uint64_t)argument6 * 8) = *(uint64_t *)(argument3 + 2);
  return;
}
}   // namespace ns_hkbInternal_hks_obj_rawsetslot_assignment_0

// @f4 0x141a36a70
namespace ns_hkbInternal_hks_prepareLError {
void hkbInternal_hks_hksi_prepareLError();

void hkbInternal_hks_prepareLError(void)
{
    hkbInternal_hks_hksi_prepareLError();
    return;
}
}   // namespace ns_hkbInternal_hks_prepareLError

// @f4 0x141a36a80
namespace ns_hkbInternal_hks_hksi_prepareLError {
// src: PC_PDB_2019 0x141a36a80

namespace hkbInternal
{
struct lua_State;

void hksi_luaL_where(lua_State* s, int level);
const char* hksi_lua_pushvfstring(lua_State* s, const char* fmt, char* argp);
void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 length);
void hksi_hks_traceback(lua_State* s, lua_State* next, int first, int count);
void hksi_lua_concat(lua_State* s, int count);

namespace hks
{
void hksi_prepareLError(lua_State* s, const char* fmt, const char* extraMessage, char* argp);
}
}

extern const char string_35;

void hkbInternal::hks::hksi_prepareLError(hkbInternal::lua_State* s, const char* fmt,
    const char* extraMessage, char* argp)
{
    int level = 4;
    hkbInternal::hksi_luaL_where(s, 0);
    hkbInternal::hksi_lua_pushvfstring(s, fmt, argp);
    if (extraMessage)
    {
        hkbInternal::hksi_lua_pushlstring(s, extraMessage, strlen(extraMessage));
        level = 5;
    }
    hkbInternal::hksi_lua_pushlstring(s, &string_35, 1);
    hkbInternal::hksi_hks_traceback(s, s, 0, 10);
    hkbInternal::hksi_lua_concat(s, level);
}
}   // namespace ns_hkbInternal_hks_hksi_prepareLError

// @f4 0x141a36b40
namespace ns_hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
namespace hkbInternal {
    struct lua_State;
    enum HksError {};
    int hkss_stringPrint(char*, unsigned __int64, char const*, ...);
    int hksi_hks_error(lua_State* s, HksError errorCode);
}
namespace hkbInternal { namespace hks {
    void hksi_prepareLError(lua_State* s, char const* fmt, char const* extraMessage, char* argp);
    class InternString
    {
    public:
        char m_pad[0x14u];
        char m_data[1];
    };
    class StructProto
    {
    public:
        char m_pad[0x18];
        InternString* m_name;
    };
    struct TypeNameTable
    {
        char m_hdr[0x10];
        const char* m_names[16];
    };
    extern TypeNameTable hkbInternal_hks_s_compilerTypeName;
    namespace StructUtil
    {
        void throwTypeError(lua_State* s, int expectedType, StructProto* expectedProto, int actualType, StructProto* actualProto, const char* fmt, char* argp);
        void throwTypeError(lua_State* s, int expectedType, StructProto* __restrict expectedProto, int actualType, StructProto* actualProto, const char* fmt, char* argp)
        {
            if (expectedType != 0)
            {
                if (actualType != 0)
                {
                    unsigned __int64 n;
                    char extra[512];
                    if (expectedType == actualType)
                    {
                        if (expectedType != 12 || expectedProto == actualProto)
                            return;
                        n = hkss_stringPrint(extra, 512, " (expected instance of '%s'", (char*)expectedProto->m_name + 0x14);
                    }
                    else if (expectedType == 12)
                        n = hkss_stringPrint(extra, 512, " (expected instance of '%s'", (char*)expectedProto->m_name + 0x14);
                    else
                        n = hkss_stringPrint(extra, 512, " (expected '%s'", hkbInternal_hks_s_compilerTypeName.m_names[(unsigned __int64)(__int64)expectedType]);
                    char* end = extra + 512;
                    char* p = extra + (unsigned __int64)n;
                    if (actualType == 12)
                        hkss_stringPrint(p, end - p, ", but got instance of '%s')", (char*)actualProto->m_name + 0x14);
                    else
                        hkss_stringPrint(p, end - p, ", but got '%s')", hkbInternal_hks_s_compilerTypeName.m_names[actualType]);
                    hksi_prepareLError(s, fmt, extra, argp);
                    hksi_hks_error(s, (HksError)-100);
                }
            }
        }
    }
}}
}   // namespace ns_hkbInternal_hks_StructUtil_throwTypeError_hkbScriptInternal

// @f4 0x141a36d60
namespace ns_hkbInternal_hks_log2ceil {
extern unsigned char s_log_2[];

uint32_t hkbInternal_hks_log2ceil(uint32_t value)
{
    uint32_t result = 0;
    value--;
    if (value >= 0x100)
    {
        do
        {
            value >>= 8;
            result += 8;
        } while (value >= 0x100);
    }
    return s_log_2[value] + result;
}
}   // namespace ns_hkbInternal_hks_log2ceil

// @f4 0x141a36e40
namespace ns_hkbInternal_hks_HASH_INTEGER {
int hkbInternal_hks_HASH_INTEGER(int a, int b) { return a & b; }
}   // namespace ns_hkbInternal_hks_HASH_INTEGER

// @f4 0x141a36e50
namespace ns_hkbInternal_hks_HASH_NUMBER {
namespace hkbInternal {
namespace hks {

// Folds two integers into the running script hash.
unsigned int hkbInternal_hks_HASH_INTEGER(unsigned int hash, unsigned int value);

// The hash of a real number: the value is truncated to an integer and folded into the running hash.
// src: PC_PDB_2019 0x141a36e50
unsigned int HASH_NUMBER(unsigned int hash, float value)
{
    return hkbInternal_hks_HASH_INTEGER(hash, (unsigned int)(int)value);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HASH_NUMBER

// @f4 0x141a36e60
namespace ns_hkbInternal_hks_GENERIC_HASH {
uint32_t hkbInternal_hks_GENERIC_HASH(uint32_t mask, uint64_t address)
{
    uint32_t hash = static_cast<uint32_t>(address >> 3);
    hash *= 0x9e3779b1;
    return hash & mask;
}
}   // namespace ns_hkbInternal_hks_GENERIC_HASH

// @f4 0x141a36e80
namespace ns_hkbInternal_hks_STRING_HASH {
uint64_t hkbInternal_hks_STRING_HASH(uint64_t mask, uint64_t value)
{
    return (((value >> 3) ^ value) >> 5 ^ value) & mask;
}
}   // namespace ns_hkbInternal_hks_STRING_HASH

// @f4 0x141a36ea0
namespace ns_hkbInternal_hks_HASH_HKS_OBJECT {
// src: PC_PDB_2019 0x141a36ea0
// Hashes a script object with the caller's mask, dispatching on its type tag.

unsigned int hkbInternal_hks_HASH_NUMBER(unsigned int mask, float value);
unsigned int hkbInternal_hks_GENERIC_HASH(unsigned int mask, const void* value, unsigned int kind);
unsigned int hkbInternal_hks_STRING_HASH(unsigned int mask, const void* value);

union HksValue
{
    const void* pointer;
    float number;
};

struct HksObject
{
    unsigned int type;
    unsigned int unused;
    HksValue value;
};

__forceinline unsigned int choose(unsigned int mask, const HksObject* object, unsigned int kind)
{
    if (kind != 0)
    {
        const void* value = object->value.pointer;
        if (--kind != 0)
            return hkbInternal_hks_GENERIC_HASH(mask, value, kind);
        return hkbInternal_hks_STRING_HASH(mask, value);
    }
    return hkbInternal_hks_HASH_NUMBER(mask, object->value.number);
}

unsigned int hkbInternal_hks_HASH_HKS_OBJECT(unsigned int mask, const HksObject* object)
{
    return choose(mask, object, (object->type & 0x0f) - 3);
}
}   // namespace ns_hkbInternal_hks_HASH_HKS_OBJECT

// @f4 0x141a36ed0
namespace ns_hkbInternal_hks_HASH_HKS_REGISTER {
extern "C" unsigned int hkbInternal_hks_HASH_NUMBER(float first, float second);
extern "C" unsigned int hkbInternal_hks_GENERIC_HASH(void* context, void* payload);
extern "C" unsigned int hkbInternal_hks_STRING_HASH(void* context, void* payload);

unsigned int hkbInternal_hks_HASH_HKS_REGISTER(void* context, const __m128* value)
{
    __m128 raw = _mm_loadu_ps((const float*)value);
    __m128i bits = _mm_castps_si128(raw);
    int type = _mm_cvtsi128_si32(bits) & 0xF;

    switch (type)
    {
    case 3:
        {
            float number = *(const float*)((const uint8_t*)value + 8);
            return hkbInternal_hks_HASH_NUMBER(number, number);
        }
    case 4:
        return hkbInternal_hks_STRING_HASH(context, (void*)(uintptr_t)_mm_cvtsi128_si64(_mm_srli_si128(bits, 8)));
    default:
        return hkbInternal_hks_GENERIC_HASH(context, (void*)(uintptr_t)_mm_cvtsi128_si64(_mm_srli_si128(bits, 8)));
    }
}
}   // namespace ns_hkbInternal_hks_HASH_HKS_REGISTER

// @f4 0x141a36f10
namespace ns_hkbInternal_hks_base_dofile {
struct State;

struct Container {
    uint8_t unk00[0x48];
    uint8_t* begin;
    uint8_t* end;
};
void* hkbInternal_luaL_checklstring(State*,uint32_t,uint32_t);
int hkbInternal_luaL_loadfile(Container* self, void* data);
void hkbInternal_lua_error(Container* self);
void hkbInternal_lua_call(Container* self, int index, int count);

int64_t hkbInternal_hks_base_dofile(Container* self)
{
    void* data = 0;
    int64_t count = (self->begin - self->end) >> 4;
    if ((int)count > 0)
    {
        data = hkbInternal_luaL_checklstring((State*)self, 1, 0);
        uint8_t* p = self->begin;
        uint8_t* end = self->end;
        while (p < end)
        {
            *(int*)p = 0;
            p += 0x10;
        }
        self->begin = end;
    }

    if (hkbInternal_luaL_loadfile(self, data))
        hkbInternal_lua_error(self);

    hkbInternal_lua_call(self, 0, -1);

    return (self->begin - self->end) >> 4;
}
}   // namespace ns_hkbInternal_hks_base_dofile

// @f4 0x141a36fb0
namespace ns_hkbInternal_hks_base_loadfile {
namespace hkbInternal
{
    struct lua_State;

    const char* luaL_optlstring(lua_State* s, int arg, const char* def, size_t* len);
    int luaL_error(lua_State* s, const char* message, ...);

    int hkbInternal_luaL_loadfile(lua_State* s, const char* text);
}

namespace hkbInternal
{
    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_chunkId;
            uint64_t m_chunkSize;
        };

        struct CallStack
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            uint64_t unk18;
            uint64_t unk20;
            uint64_t unk28;
        };

        struct HksObject
        {
            uint32_t type;
            uint32_t meta;
            uint64_t value;
        };

        struct ApiStack
        {
            HksObject* top;
        };
    }

    struct lua_State
    {
        hks::ChunkHeader base;
        void* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    namespace hks
    {
        int base_loadfile(lua_State* s);
    }
}

// src: PC_PDB_2019 0x141a36fb0
int hkbInternal::hks::base_loadfile(hkbInternal::lua_State* s)
{
    const char* text = hkbInternal::luaL_optlstring(s, 1, 0, 0);
    if (text == 0)
        return hkbInternal::luaL_error(s, "Filename not provided to loadfile(). The Havok Script VM does not support getting the name from STDIN.");

    if (hkbInternal::hkbInternal_luaL_loadfile(s, text) != 0)
    {
        hkbInternal::hks::HksObject* top = s->m_apistack.top;
        hkbInternal::hks::HksObject* next = top + 1;
        top->type = 0;
        s->m_apistack.top = next;

        std::swap(next[-1], next[-2]);

        s->m_apistack.top = next;
        return 2;
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_base_loadfile

// @f4 0x141a37040
namespace ns_hkbInternal_hks_base_loadstring {
namespace hkbInternal {

struct lua_State {
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    uint64_t pad20;
    uint64_t pad28;
    uint64_t pad30;
    uint64_t pad38;
    uint64_t pad40;
    struct Slot* top;
};

struct Slot {
    unsigned int type;
    unsigned int pad4;
    uint64_t value;
};

const char* luaL_checklstring(lua_State* L, int n, uint64_t* len);
const char* luaL_optlstring(lua_State* L, int n, const char* def, uint64_t* len);
int luaL_loadbuffer(lua_State* L, const char* buf, uint64_t size, const char* name);

namespace hks {

// src: PC_PDB_2019 0x141a37040
int base_loadstring(lua_State* L)
{
    uint64_t len = 0;
    const char* text = luaL_checklstring(L, 1, &len);
    const char* name = luaL_optlstring(L, 2, text, 0);
    if (luaL_loadbuffer(L, text, len, name) != 0)
    {
        Slot* p = L->top;
        p->type = 0;
        Slot* hi = p + 1;
        L->top = hi;
        uint64_t* w = (uint64_t*)hi;
        uint64_t a = w[-4];
        uint64_t d = w[-1];
        uint64_t c = w[-2];
        w[-2] = a;
        uint64_t b = w[-3];
        w[-1] = b;
        w[-4] = c;
        w[-3] = d;
        L->top = hi;
        return 2;
    }
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_base_loadstring

// @f4 0x141a370f0
namespace ns_hkbInternal_hks_base_print {
namespace hkbInternal {
typedef struct {
    unsigned __int64 value;
    unsigned __int64 type;
} HksObject;
typedef struct {
    char pad0[0x48];
    unsigned char* top;
    unsigned char* base;
    char pad1[0x18];
    HksObject globals;
} lua_State;

void hksi_lua_pushlstring(lua_State*, char const*, unsigned __int64);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
void hksi_lua_pushvalue(lua_State*, int);
char const* hks_obj_tolstring(lua_State*, HksObject*, unsigned __int64*);
int luaL_argerror(lua_State*, int, char const*);
extern "C" void hkbInternal_lua_call(lua_State*, int, int);
extern "C" {
extern char string_1713[];
extern char string_50[];
extern char string_362[];
extern char string_35[];
extern char string_1821[];
extern void (*const imp_printf)(char const*, ...);
}

namespace hks {
// src: PC_PDB_2019 0x141a370f0
int base_print(lua_State* s) {
    int index = 1;
    int count = (int)((s->top - s->base) >> 4);
    if (count >= index) {
        do {
            HksObject key = s->globals;
            hksi_lua_pushlstring(s, string_1713, 8);
            HksObject current = *(HksObject*)(s->top - 0x10);
            HksObject value = hks_obj_getfield(s, key, current);
            unsigned char* top = s->top;
            *(HksObject*)(top - 0x10) = value;
            s->top = top;
            hksi_lua_pushvalue(s, index);
            hkbInternal_lua_call(s, 1, 1);
            unsigned char* item = s->top - 0x10;
            if (item < s->base)
                goto argerror;
            char const* text = hks_obj_tolstring(s, (HksObject*)item, 0);
            if (!text)
                goto argerror;
            imp_printf(string_50, text);
            if (index < count)
                imp_printf(string_362);
            ++index;
        } while (index <= count);
    }
    imp_printf(string_35);
    return 0;
argerror:
    return luaL_argerror(s, index, string_1821);
}
}
}
}   // namespace ns_hkbInternal_hks_base_print

// @f4 0x141a37220
namespace ns_hkbInternal_hks_base_newproxy {
// Havok Script (hks) base library: newproxy, after Lua 5.1's lbaselib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            int b;
        };
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TBOOLEAN = 1,
        LUA_TLIGHTUSERDATA = 2,
        LUA_TUSERDATA = 7
    };

    void* lua_newuserdata(lua_State* L, size_t sz);
    void lua_createtable(lua_State* L, int narr, int nrec);
    int hks_obj_getmetatable(lua_State* L, const HksObject* o, HksObject* res);
    int hks_obj_setmetatable(lua_State* L, const HksObject* o, const HksObject* mt);

    __forceinline int hksi_lua_gettop(lua_State* L)
    {
        return (int)(L->m_top - L->m_base);
    }

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline int hksi_lua_isboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        if ((o->t & 0xf) != LUA_TBOOLEAN)
            return 0;
        return 1;
    }

    __forceinline int hksi_lua_toboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        int t = o->t & 0xf;
        return !(t == LUA_TNIL || (t == LUA_TBOOLEAN && o->b == 0));
    }

    __forceinline int hksi_lua_isuserdata(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        int t = o->t & 0xf;
        return t == LUA_TUSERDATA || t == LUA_TLIGHTUSERDATA;
    }

    __forceinline int hksi_lua_getmetatable(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        HksObject* top = L->m_top;
        if (!hks_obj_getmetatable(L, o, top))
            return 0;
        L->m_top = top + 1;
        return 1;
    }

    __forceinline void hksi_lua_setmetatable(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= top)
            return;
        hks_obj_setmetatable(L, o, top - 1);
        L->m_top -= 1;
    }

    __forceinline void hksi_lua_remove(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        if (idx > 0)
            idx = idx - (int)(top - L->m_base) - 1;   // as an index from the top
        ptrdiff_t n = idx;
        if (idx < 0)
        {
            HksObject* p = top + n;
            __movsq((unsigned __int64*)p, (unsigned __int64*)(p + 1), ((size_t)(-n) << 4) >> 3);
        }
        L->m_top = top - 1;
    }
}

// src: PC_PDB_2019 0x141a37220
int hkbInternal_hks_base_newproxy(hkbInternal::lua_State* L)   // newproxy
{
    using namespace hkbInternal;
    if (hksi_lua_gettop(L) > 0)
    {
        hksi_lua_settop(L, 1);
        lua_newuserdata(L, 1);   // create proxy
        if (hksi_lua_isboolean(L, 1))
        {
            if (!hksi_lua_toboolean(L, 1))
                goto done;   // no metatable
            lua_createtable(L, 5, 5);   // a new metatable
            hksi_lua_setmetatable(L, 2);
        }
        else if (hksi_lua_isuserdata(L, 1) && hksi_lua_getmetatable(L, 1))
            hksi_lua_setmetatable(L, 2);
done:
        hksi_lua_remove(L, 1);
        return 1;
    }
    lua_newuserdata(L, 1);   // create proxy
    return 1;
}
}   // namespace ns_hkbInternal_hks_base_newproxy

// @f4 0x141a37380
namespace ns_hkbInternal_hks_base_setfenv {
// src: PC_PDB_2019 0x141a37380 hkbInternal::hks::base_setfenv
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
struct lua_Debug { char data[0x250]; }; // src: reasoned (frame size)
void luaL_checkany(lua_State* s, int narg);
void hkbInternal_luaL_checktype(lua_State* s, int narg, int t);          // luaL_checktype
float hks_obj_tonumber(lua_State* s, const HksObject* o);
int luaL_checkinteger(lua_State* s, int narg);
void luaL_argcheck(lua_State* s, int cond, int narg, const char* msg);
int hkbInternal_lua_getstack(lua_State* s, int level, lua_Debug* ar);  // lua_getstack (folded symbol)
int hkbInternal_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar); // lua_getinfo (folded symbol)
int luaL_error(lua_State* s, const char* fmt, ...);
int hks_obj_setfenv(lua_State* s, const HksObject* o, const HksObject* env);
namespace hks {
#pragma float_control(except, off)
#pragma float_control(precise, off)
static inline int lua_type1(lua_State* s)
{
  HksObject* o = s->m_base;
  return o < s->m_top ? (int)(o->t & 0xf) : -1;
}
static inline float lua_tonumber1(lua_State* s)
{
  HksObject* o = s->m_base;
  return o < s->m_top ? hks_obj_tonumber(s, o) : 0.0f;
}
int base_setfenv(lua_State* s)
{
  luaL_checkany(s, 1);
  hkbInternal_luaL_checktype(s, 2, 5);
  HksObject* newTop = s->m_base + 2;
  for (HksObject* p = s->m_top; p < newTop; p++) p->t = 0;
  s->m_top = newTop;
  if (lua_type1(s) == 3) {
    float f = lua_tonumber1(s);
    if (f == 0.0f) {
      HksObject* top = s->m_top;
      top->v = (unsigned long long)s;
      top->t = 8;
      s->m_top = top + 1;
      HksObject* p = s->m_top;
      *(p - 3) = *(p - 1);
      s->m_top = p - 1;
      if (s->m_top - 2 >= s->m_base) hks_obj_setfenv(s, s->m_top - 2, s->m_top - 1);
      s->m_top--;
      return 0;
    }
    int level = luaL_checkinteger(s, 1);
    luaL_argcheck(s, level >= 0, 1, "level must be non-negative");
    lua_Debug ar;
    if (hkbInternal_lua_getstack(s, level, &ar) == 0)
      return luaL_error(s, "Invalid level %d", level);
    hkbInternal_lua_getinfo(s, "f", &ar);
    HksObject* t = s->m_top - 1;
    *s->m_base = *t;
    s->m_top = t;
  }
  if (s->m_base < s->m_top) hks_obj_setfenv(s, s->m_base, s->m_top - 1);
  s->m_top--;
  return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_base_setfenv

// @f4 0x141a37530
namespace ns_hkbInternal_hks_base_getfenv {
extern char string_1815;
extern char string_1816;

struct HksObject {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
};

struct LuaState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    HksObject* top;
    HksObject* base;
};

struct Debug {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
};

int hkbInternal_hks_obj_isnumber(LuaState* state, const HksObject* object);
float hkbInternal_hks_obj_tonumber(LuaState* state, const HksObject* object);
void hkbInternal_luaL_argcheck(LuaState* state, int condition, int argument, const char* message);
int hkbInternal_lua_getstack(LuaState* state, int level, Debug* debug);
int hkbInternal_luaL_error(LuaState* state, const char* format, ...);
int hkbInternal_lua_getinfo(LuaState* state, const char* what, Debug* debug);
void hkbInternal_hks_obj_getfenv(LuaState* state, const HksObject* source, HksObject* target);

// src: PC_PDB_2019 0x141a37530
namespace hkbInternal { namespace hks {
int base_getfenv(LuaState* state);
}}

int hkbInternal::hks::base_getfenv(LuaState* state)
{
    Debug debug;
    int level = 0;

    int count = static_cast<int>(state->top - state->base);
    if (count > 0)
    {
        if (state->base >= state->top)
            goto noNumber;
        if (!hkbInternal_hks_obj_isnumber(state, state->base))
            goto noNumber;

        if (state->base >= state->top)
            level = 0;
        else
            level = static_cast<int>(hkbInternal_hks_obj_tonumber(state, state->base));

        HksObject* start = state->top;
        HksObject* finish = state->base;
        while (start < finish)
        {
            start->unk00 = 0;
            ++start;
        }
        state->top = finish;

        if (level == 0)
        {
            finish->unk08 = state;
            finish->unk00 = 8;
            state->top = finish + 1;
            goto pushResult;
        }

        hkbInternal_luaL_argcheck(state, level >= 0, 1, "level must be non-negative");
        if (!hkbInternal_lua_getstack(state, level, &debug))
            return hkbInternal_luaL_error(state, "invalid level %d", level);
        hkbInternal_lua_getinfo(state, &string_1815, &debug);

        HksObject* last = state->top - 1;
        if (last < state->base)
            goto pushResult;
        if ((last->unk00 & 0xf) != 0)
            goto pushResult;
        return hkbInternal_luaL_error(state, &string_1816, level);

    noNumber:
        {
            HksObject* base = state->base;
            HksObject* top = state->top;
            if (top > base && (base->unk00 & 0xf) == 9)
                goto pushResult;
            HksObject* scan = top;
            while (scan < base)
            {
                scan->unk00 = 0;
                ++scan;
            }
            HksObject* slot = base;
            slot->unk08 = state;
            slot->unk00 = 8;
            state->top = slot + 1;
            goto pushResult;
        }
    }
    else
    {
        if (!hkbInternal_lua_getstack(state, 1, &debug))
            return hkbInternal_luaL_error(state, "Invalid level");
        hkbInternal_lua_getinfo(state, &string_1815, &debug);
    }

pushResult:
    {
        HksObject* base = state->base;
        HksObject* top = state->top;
        if (base >= top)
        {
            HksObject* slot = top;
            slot->unk00 = 0;
            state->top = slot + 1;
        }
        else
        {
            hkbInternal_hks_obj_getfenv(state, base, top);
            state->top = top + 1;
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_base_getfenv

// @f4 0x141a37720
namespace ns_hkbInternal_hks_base_getmetatable {
namespace hkbInternal {

enum HksObjectType
{
    TANY = 0xFFFFFFFE,
    TNONE = 0xFFFFFFFF,
    TNIL = 0x0,
    TBOOLEAN = 0x1,
    TLIGHTUSERDATA = 0x2,
    TNUMBER = 0x3,
    TSTRING = 0x4,
    TTABLE = 0x5,
    TFUNCTION = 0x6,
    TUSERDATA = 0x7,
    TTHREAD = 0x8,
    TIFUNCTION = 0x9,
    TCFUNCTION = 0xA,
    TUI64 = 0xB,
    TSTRUCT = 0xC,
    NUM_TYPE_OBJECTS = 0xE
};

struct lua_State;

namespace hks {
struct cclosure;
struct HksGlobal;
struct HashTable;
struct InternString;
struct StructInst;
struct UserData;
}

union HksValue
{
    hks::cclosure *cClosure;
    hks::HashTable *table;
    hks::InternString *str;
    hks::UserData *userData;
    hks::StructInst *tstruct;
    lua_State *thread;
    void *ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {

struct ApiStack
{
    HksObject *top;
    HksObject *base;
    HksObject *alloc_top;
    HksObject *bottom;
};

struct CallStack
{
    struct ActivationRecord
    {
        HksObject *m_base;
        const void *m_returnAddress;
        __int16 m_tailCallDepth;
        __int16 m_numVarargs;
        int m_numExpectedReturns;
    };

    ActivationRecord *m_records;
    ActivationRecord *m_lastrecord;
    ActivationRecord *m_current;
    const void *m_current_lua_pc;
    const void *m_hook_return_addr;
    int m_hook_level;
};

struct GenericChunkHeader
{
    unsigned __int64 m_flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader *m_next;
};

}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal *m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

int hks_obj_getmetatable(lua_State *s, const HksObject *obj, HksObject *ret);
HksObject hks_obj_getfield(lua_State *s, HksObject table, HksObject key);
void luaL_checkany(lua_State *s, int narg);
void hksi_lua_pushlstring(lua_State *s, const char *str, unsigned __int64 len);

namespace hks {

// src: PC_PDB_2019 0x141a37720
int base_getmetatable(lua_State *s)
{
    luaL_checkany(s, 1);
    HksObject *base = s->m_apistack.base;
    HksObject *top = s->m_apistack.top;
    if (base < top && hks_obj_getmetatable(s, base, top))
    {
        s->m_apistack.top = top + 1;
        HksObject metatable = s->m_apistack.top[-1];
        hksi_lua_pushlstring(s, "__metatable", 11);
        HksObject value = hks_obj_getfield(s, metatable, s->m_apistack.top[-1]);
        // Q14: __restrict on the popped top pointer keeps the pop/push arithmetic in rcx
        HksObject * __restrict popped = s->m_apistack.top;
        s->m_apistack.top = popped - 1;
        HksObject *dst = s->m_apistack.top;
        *dst = value;
        s->m_apistack.top = dst + 1;
        HksObject *slot = s->m_apistack.top - 1;
        if (slot < s->m_apistack.base)
            return 1;
        if ((slot->t & 0xF) == TNIL)
        {
            s->m_apistack.top = slot;
            return 1;
        }
        return 1;
    }
    HksObject *pushed = s->m_apistack.top;
    pushed->t = TNIL;
    s->m_apistack.top = pushed + 1;
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_base_getmetatable

// @f4 0x141a37820
namespace ns_hkbInternal_hks_base_setmetatable {
namespace hkbInternal {

struct HksObject { uint32_t type; uint32_t pad; uint64_t value; };

struct lua_State
{
    char pad[0x48];
    HksObject* top;             // 0x48
    HksObject* stack;           // 0x50
};

int hks_obj_setmetatable(lua_State* L, const HksObject* obj, const HksObject* metatable);
void luaL_argcheck(lua_State* L, int cond, int arg, const char* msg);
int luaL_error(lua_State* L, const char* fmt, ...);
int luaL_getmetafield(lua_State* L, int obj, const char* name);
void hksL_checktable(lua_State* L, int idx);

extern const char string_1818[];
extern const char string_1817[];
extern const char string_1819[];

namespace hks {

static inline bool istable(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && ((o->type & 0xf) == 5 || (o->type & 0xf) == 0xc);
}
static inline bool isstruct(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && (o->type & 0xf) == 0xc;
}
static inline bool isnil(lua_State* L, int idx)
{
    HksObject* o = L->stack + (idx - 1);
    return o < L->top && (o->type & 0xf) == 0;
}

// src: PC_PDB_2019 0x141a37820
int base_setmetatable(lua_State* L)
{
    hksL_checktable(L, 1);
    luaL_argcheck(L, istable(L, 2) || isstruct(L, 2) || isnil(L, 2), 2, string_1818);
    if (luaL_getmetafield(L, 1, string_1817))
        return luaL_error(L, string_1819);
    HksObject* newtop = L->stack + 2;
    HksObject* t = L->top;
    while (t < newtop)
    {
        t->type = 0;
        t++;
    }
    L->top = newtop;
    if (L->stack < newtop)
    {
        hks_obj_setmetatable(L, L->stack, newtop - 1);
        L->top--;
    }
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_base_setmetatable

// @f4 0x141a37910
namespace ns_hkbInternal_hks_base_collectgarbage {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: base_collectgarbage
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* __restrict alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		unsigned int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}

namespace hkbInternal {
	int luaL_checkoption(hkbInternal::lua_State * s, int narg, char const * def, char const * const * const lst);
	int luaL_optinteger(hkbInternal::lua_State * s, int narg, int d);
	int lua_gc(hkbInternal::lua_State * s, int what, int data);
}
extern char const * const s_gcnames[];
extern const int s_gctypes[];
// ref: Lua 5.1.5 lbaselib.c luaB_collectgarbage (MIT), the base of Havok Script
namespace hkbInternal { namespace hks {
int base_collectgarbage(hkbInternal::lua_State* s)
{
	int o = hkbInternal::luaL_checkoption(s, 1, "collect", s_gcnames);
	int ex = hkbInternal::luaL_optinteger(s, 2, -1);
	int res = hkbInternal::lua_gc(s, s_gctypes[o], ex);
	switch (s_gctypes[o])
	{
	case 3:
	{
		HksObject* t = s->m_apistack.top;
		float v = (float)res + (float)hkbInternal::lua_gc(s, 4, 0) * 0.0009765625f;
		t = s->m_apistack.top;
		t->t = 3;
		t->v.number = v;
		s->m_apistack.top = t + 1;
		return 1;
	}
	case 0x5:
	{
		HksObject* t = s->m_apistack.top;
		t->t = 1;
		t->v.boolean = res != 0;
		s->m_apistack.top = t + 1;
		return 1;
	}
	default:
	{
		HksObject* t = s->m_apistack.top;
		t->t = 3;
		t->v.number = (float)res;
		s->m_apistack.top = t + 1;
		return 1;
	}
	}
}
}}
}   // namespace ns_hkbInternal_hks_base_collectgarbage

// @f4 0x141a37a20
namespace ns_hkbInternal_hks_base_error {
namespace hkbInternal {

struct HksObject {
    unsigned int t;
    unsigned int pad;
    long long v;
};

struct ApiStack {
    HksObject* m_top;
    HksObject* m_bottom;
    HksObject* m_max;
    HksObject* m_base;
};

struct lua_State {
    char m_header[0x48];
    ApiStack m_apistack;
};

}  // namespace hkbInternal

using namespace hkbInternal;

extern "C" { extern const char str_ndProcessThread[]; }
int hkbInternal_luaL_optinteger(lua_State* s, int aiArg, int aiDefault);
void hkbInternal_luaL_where(lua_State* s, int aiLevel);
HksObject hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* apStr, unsigned long long auiLen, unsigned int auiHash);
void hkbInternal_hks_traceback(lua_State* s, lua_State* s2, int aiLevel, int aiMax);
void hkbInternal_lua_concat(lua_State* s, int aiNum);
int hkbInternal_lua_error(lua_State* s);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a37a20
int base_error(lua_State* s);

} }

// src: PC_PDB_2019 0x141a37a20
int hkbInternal::hks::base_error(lua_State* s)
{
    int level = hkbInternal_luaL_optinteger(s, 2, 1);
    HksObject* newTop = s->m_apistack.m_bottom + 1;
    for (HksObject* p = s->m_apistack.m_top; p < newTop; ++p)
        p->t = 0;
    s->m_apistack.m_top = newTop;
    if (level > 0 && s->m_apistack.m_bottom < newTop && (s->m_apistack.m_bottom->t & 0xf) - 3 <= 1) {
        hkbInternal_luaL_where(s, level);
        HksObject* top = s->m_apistack.m_top;
        HksObject moved = top[-1];
        long long count = (int)(top - s->m_apistack.m_bottom);
        HksObject* p = top;
        if (count > 1) {
            long long i = count - 1;
            do { p[-1] = p[-2]; --p; } while (--i);
        }
        (top - count)[0] = moved;
        s->m_apistack.m_top = top;
        HksObject str = hkbInternal_hks_obj_newlstringhashed(s, &str_ndProcessThread[0x10], 1, 0x6b36abba);
        HksObject* pushTop = s->m_apistack.m_top;
        *pushTop = str;
        s->m_apistack.m_top = pushTop + 1;
        hkbInternal_hks_traceback(s, s, level - 1, 10);
        hkbInternal_lua_concat(s, 4);
    }
    return hkbInternal_lua_error(s);
}
}   // namespace ns_hkbInternal_hks_base_error

// @f4 0x141a37b80
namespace ns_hkbInternal_hks_base_pcall {
namespace hkbInternal
{
	struct HksObject
	{
		int t;
		int pad04;
		union
		{
			void* v;
			int b;
		};
	};

	struct lua_State
	{
		unsigned char pad00[0x48];
		HksObject* m_top;
		HksObject* m_base;
	};

	void luaL_checkany(lua_State* s, int narg);

	// hksi_lua_pcall (the map names this address lua_pushvfstring; identical code was folded there).
	int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

	__forceinline int lua_gettop(lua_State* s)
	{
		return static_cast<int>(s->m_top - s->m_base);
	}

	__forceinline void lua_pushboolean(lua_State* s, int b)
	{
		HksObject* top = s->m_top;
		top->t = 1;
		top->b = (b != 0);
		s->m_top = top + 1;
	}

	// The inline form of lua_insert(s, 1).
	__forceinline void InsertAtBottom(lua_State* s)
	{
		HksObject* top = s->m_top;
		HksObject* p = top - 1;
		HksObject value = *p;
		__int64 n = lua_gettop(s);
		for (__int64 i = n; i > 1; --i)
		{
			HksObject* q = p - 1;
			*p = *q;
			p = q;
		}
		top[-n] = value;
		s->m_top = top;
	}

	namespace hks
	{
		int base_pcall(lua_State* s);
	}
}

// src: PC_PDB_2019 0x141a37b80
int hkbInternal::hks::base_pcall(lua_State* s)
{
	const int nargs = lua_gettop(s) - 1;
	luaL_checkany(s, 1);
	const int status = lua_pcall(s, nargs, -1, 0);
	int ok = (status == 0);
	lua_pushboolean(s, ok);
	InsertAtBottom(s);
	return lua_gettop(s);
}
}   // namespace ns_hkbInternal_hks_base_pcall

// @f4 0x141a37c50
namespace ns_hkbInternal_hks_base_xpcall {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    void* ptr;
    int boolean;
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

struct HksGlobal;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* records;
    ActivationRecord* end;
    ActivationRecord* current;
    const hksInstruction* currentPC;
    const hksInstruction* hookReturnAddress;
    int hookLevel;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

enum { kNilType = 0, kBooleanType = 1 };

void luaL_checkany(lua_State* s, int index);
int lua_pcall(lua_State* s, int nargs, int nresults, int errfunc);

namespace hks
{
// src: PC_PDB_2019 0x141a37c50
int base_xpcall(lua_State* s)
{
    luaL_checkany(s, 2);
    HksObject* end = s->m_apistack.base + 2;
    for (HksObject* slot = s->m_apistack.top; slot < end; ++slot)
        slot->t = kNilType;
    s->m_apistack.top = end;

    int count = static_cast<int>(end - s->m_apistack.base);
    HksObject handler = end[-1];
    for (int i = 1; i < count; ++i)
        end[-i] = end[-i - 1];
    end[-count] = handler;
    s->m_apistack.top = end;

    int success = lua_pcall(s, 0, -1, 1) == 0;
    HksObject* top = s->m_apistack.top;
    top->t = kBooleanType;
    top->v.boolean = success != 0;
    s->m_apistack.top = ++top;
    *s->m_apistack.base = top[-1];
    s->m_apistack.top = --top;
    return static_cast<int>(top - s->m_apistack.base);
}
}
}
}   // namespace ns_hkbInternal_hks_base_xpcall

// @f4 0x141a37d60
namespace ns_hkbInternal_hks_base_load_reader {
namespace hkbInternal {

struct HksObject {
	int type;
	char pad[0xc];
};

struct HksGlobal {
	char pad[0x1c8];
	HksObject registry;
};

struct lua_State {
	char pad0[0x10];
	HksGlobal* global;
	char pad1[0x30];
	HksObject* top;
	HksObject* stack;
};

struct ReaderData {
	int writeIndex;
	int readIndex;
};

void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);
const char* hks_obj_tolstring(lua_State*, HksObject*, size_t*);
void hks_obj_rawseti(lua_State*, const HksObject*, int, const HksObject*);
int luaL_error(lua_State*, const char*, ...);

inline int lua_type(lua_State* L, int idx)
{
	HksObject* o = L->top + idx;
	if (o < L->stack)
		return 6;
	int t = o->type & 0xf;
	return (unsigned)(t - 9) > 1 ? t : 6;
}

inline const char* lua_tolstring(lua_State* L, int idx, size_t* len)
{
	HksObject* o = L->top + idx;
	if (o < L->stack)
		return NULL;
	return hks_obj_tolstring(L, o, len);
}

} // namespace hkbInternal

extern "C" {
void hkbInternal_luaL_checkstack(hkbInternal::lua_State*, int, const char*);
void hkbInternal_lua_call(hkbInternal::lua_State*, int, int);
}

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a37d60
const char* base_load_reader(lua_State* L, const ReaderData* data, size_t* size)
{
	hkbInternal_luaL_checkstack(L, 2, "too many nested functions");

	HksObject* top = L->top;
	hks_obj_rawgeti(L, &L->global->registry, data->readIndex, top);
	L->top = top + 1;
	hkbInternal_lua_call(L, 0, 1);

	int type = lua_type(L, -1);
	switch (type) {
	case 0:
		*size = 0;
		return NULL;
	case 4: {
		const char* str = lua_tolstring(L, -1, size);
		hks_obj_rawseti(L, &L->global->registry, data->writeIndex, L->top - 1);
		L->top -= 1;
		return str;
	}
	default:
		luaL_error(L, "reader function must return a string");
		return NULL;
	}
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_base_load_reader

// @f4 0x141a37e70
namespace ns_hkbInternal_hks_base_load {
struct Slot
{
    uint32_t kind;
    uint32_t unk04;
    uint64_t payload;
};

struct Parser
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Slot* cursor;
    Slot* input;
};

struct Pair
{
    uint32_t first;
    uint32_t second;
};

extern "C" char string_1820[];
extern "C" char string_2[];

extern "C" void* hkbInternal_luaL_optlstring(Parser* state, uint32_t mode, const char* name, uint32_t flags);
extern "C" void hkbInternal_luaL_checktype(Parser* state, uint32_t first, uint32_t second);
extern "C" void hkbInternal_hksi_lua_pushlstring(Parser* state, const char* text, uint32_t flags);
extern "C" uint32_t hkbInternal_luaL_ref(Parser* state, int32_t index);
extern "C" void hkbInternal_hks_base_load_reader();
extern "C" uint32_t hkbInternal_lua_load(Parser* state, void (*callback)(), Pair* pair, void* context);
extern "C" void hkbInternal_luaL_unref(Parser* state, int32_t index, uint32_t value);

// src: PC_PDB_2019 0x141a37e70
uint32_t hkbInternal_hks_base_load(Parser* state)
{
    void* context = hkbInternal_luaL_optlstring(state, 2, string_1820, 0);
    hkbInternal_luaL_checktype(state, 1, 6);
    hkbInternal_hksi_lua_pushlstring(state, string_2, 0);

    Pair pair;
    pair.first = hkbInternal_luaL_ref(state, -10000);
    Slot* source = state->input;
    Slot* dest = state->cursor;
    *dest = *source;
    state->cursor = dest + 1;
    pair.second = hkbInternal_luaL_ref(state, -10000);

    uint32_t result = hkbInternal_lua_load(state, hkbInternal_hks_base_load_reader, &pair, context);
    hkbInternal_luaL_unref(state, -10000, pair.first);
    hkbInternal_luaL_unref(state, -10000, pair.second);

    if (result == 0)
        return result + 1;

    Slot* top = state->cursor;
    top->kind = 0;
    state->cursor = top + 1;
    Slot* p = top + 1;
    uint64_t a0 = *(uint64_t*)&p[-2].kind;
    uint64_t a1 = p[-2].payload;
    uint64_t b1 = p[-1].payload;
    uint64_t b0 = *(uint64_t*)&p[-1].kind;
    *(uint64_t*)&p[-1].kind = a0;
    *(uint64_t*)&p[-1].payload = a1;
    *(uint64_t*)&p[-2].kind = b0;
    *(uint64_t*)&p[-2].payload = b1;
    state->cursor = p;
    return 2;
}
}   // namespace ns_hkbInternal_hks_base_load

// @f4 0x141a37fa0
namespace ns_hkbInternal_hks_base_next {
void hkbInternal_hksL_checktable(void*, int);
void hkbInternal_vm_intern_next(void*);

void hkbInternal_hks_base_next(void* apArg1)
{
    hkbInternal_hksL_checktable(apArg1, 1);
    hkbInternal_vm_intern_next(apArg1);
}
}   // namespace ns_hkbInternal_hks_base_next

// @f4 0x141a37fd0
namespace ns_hkbInternal_hks_base_pairs {
// Havok Script base library: the pairs() helper for tables.
// src: PDB 1.10.155 (hkbInternal::hks::base_pairs)
//
// The shared headers do not define the Havok Script state yet, so this unit
// carries the small part of it the function touches (accepted, flagged).

namespace hkbInternal
{
    // A tagged Lua value. This build keeps the tag word first.
    struct TValue
    {
        int tt;
        int padding;
        void* value;
    };

    // A C closure; its upvalue array begins at offset 0x30.
    struct CClosure
    {
        unsigned char prefix[0x30];
        TValue upvalue[1];
    };

    struct lua_State
    {
        unsigned char prefix[0x48];
        TValue* top;   // 0x48
        TValue* base;  // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_REGISTRYINDEX = -10000,
        LUA_GLOBALSINDEX = -10002
    };

    // Validates that the argument at the given index is a table.
    void hksL_checktable(lua_State* L, int index);

    inline CClosure* clvalue(const TValue* object)
    {
        return static_cast<CClosure*>(object->value);
    }

    inline TValue* index2adr(lua_State* L, int idx)
    {
        if (idx > 0)
            return L->base + (idx - 1);
        if (idx > LUA_REGISTRYINDEX)
            return L->top + idx;
        idx = LUA_GLOBALSINDEX - idx;
        return &clvalue(L->base - 1)->upvalue[idx - 1];
    }

    inline void lua_pushvalue(lua_State* L, int idx)
    {
        TValue* source = index2adr(L, idx);
        TValue* top = L->top;
        *top = *source;
        L->top = top + 1;
    }

    inline void lua_pushnil(lua_State* L)
    {
        TValue* top = L->top;
        top->tt = LUA_TNIL;
        L->top = top + 1;
    }
}

int hkbInternal_hks_base_pairs(hkbInternal::lua_State* L)
{
    hkbInternal::hksL_checktable(L, 1);
    hkbInternal::lua_pushvalue(L, hkbInternal::LUA_GLOBALSINDEX - 1);
    hkbInternal::lua_pushvalue(L, 1);
    hkbInternal::lua_pushnil(L);
    return 3;
}
}   // namespace ns_hkbInternal_hks_base_pairs

// @f4 0x141a38040
namespace ns_hkbInternal_hks_base_hpairs {
namespace hkbInternal {

struct HksClosure;

union HksValue {
    HksClosure* cClosure;
    void* ptr;
    uint64_t u64;
};

struct HksObject {
    int t;
    HksValue v;
};

struct HksClosure {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    HksObject m_upvalues[1];
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
};

struct lua_State {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    ApiStack m_apistack;
};

void hksL_checktable(lua_State* s, int narg);

inline void pushobject(lua_State* s, const HksObject* obj) {
    HksObject* top = s->m_apistack.top;
    *top = *obj;
    s->m_apistack.top = top + 1;
}

inline void pushnil(lua_State* s) {
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    top++;
    s->m_apistack.top = top;
    top[-1].v.ptr = 0;
}

namespace hks {

// src: PC_PDB_2019 0x141a38040
int base_hpairs(lua_State* s) {
    hksL_checktable(s, 1);
    pushobject(s, &s->m_apistack.base[-1].v.cClosure->m_upvalues[0]);
    pushobject(s, &s->m_apistack.base[0]);
    pushnil(s);
    return 3;
}

}
}
}   // namespace ns_hkbInternal_hks_base_hpairs

// @f4 0x141a380b0
namespace ns_hkbInternal_hks_base_ipairs {
// src: PC_PDB_2019 0x141a380b0

namespace hkbInternal
{
    union HksValue
    {
        void*        p;
        double       n;
        int          i;
        unsigned int u;
    };

    struct HksObject
    {
        unsigned int t;     // +0x00
        HksValue     v;     // +0x08
    };

    struct ApiStack
    {
        HksObject* top;         // +0x00
        HksObject* base;        // +0x08
        HksObject* alloc_top;   // +0x10
        HksObject* bottom;      // +0x18
    };

    struct lua_State
    {
        char      m_unknown[0x48];
        ApiStack  m_apistack;   // +0x48
    };

    // 0x141a109f0
    void hksL_checktable(lua_State* s, int n);

    namespace hks
    {
        // Pushes the ipairs iterator, the table and 0, and reports three results.
        int base_ipairs(lua_State* s)      // 0x141a380b0
        {
            hkbInternal::hksL_checktable(s, 1);

            ApiStack&  st = s->m_apistack;
            const HksObject* fn = (const HksObject*)((const char*)st.base[-1].v.p + 0x30);

            HksObject* p = st.top;
            *p = *fn;
            st.top = p + 1;

            HksObject* t = st.top;
            t[0] = *st.base;
            t[1].v.i = 0;
            t[1].t = 3;
            st.top = t + 2;
            return 3;
        }
    }
}
}   // namespace ns_hkbInternal_hks_base_ipairs

// @f4 0x141a38120
namespace ns_hkbInternal_hks_base_type {
// src: PC_PDB_2019 0x141a38120
namespace hkbInternal {
struct HksObject { unsigned long long a; unsigned long long b; };
struct HksGlobal { char pad[0x208]; HksObject m_names[64]; };
struct lua_State {
  char pad0[0x10]; HksGlobal* m_global; char pad1[0x30]; HksObject* m_top; HksObject* m_base;
};
int luaL_argerror(lua_State* s, int narg, const char* msg);
namespace hks {
int base_type(lua_State* s)
{
  int type = *(unsigned int*)s->m_base & 0xf;
  if (type == -1)
    luaL_argerror(s, 1, "value expected");
  const HksObject* name = &s->m_global->m_names[type + 0x1b];
  HksObject* top = s->m_top;
  top->a = name->a;
  top->b = name->b;
  s->m_top = top + 1;
  return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_base_type

// @f4 0x141a38190
namespace ns_hkbInternal_hks_base_istable {
extern "C" void hkbInternal_luaL_checkany(void* s, int kind);

struct HksToken
{
    int type;
    uint8_t pad08[4];
    int flags;
    uint8_t pad10[4];
};

struct HksStack
{
    uint8_t pad00[0x48];
    HksToken* top;
    HksToken* end;
};

// src: PC_PDB_2019 0x141a38190
int base_istable(HksStack* s)
{
    hkbInternal_luaL_checkany(s, 1);

    HksToken* current = s->end;
    HksToken* base = s->top;

    int tokenType;
    if (current >= base) {
        tokenType = -1;
    } else {
        int kind = current->type & 0xf;
        int adjusted = kind - 9;
        tokenType = (unsigned int)adjusted > 1 ? kind : 6;
    }

    HksToken* destination = base - 1;
    s->top = destination;

    if (tokenType == 5 || tokenType == 0xc) {
        destination->flags = 1;
        destination->type = 1;
        s->top = destination + 1;
        return 1;
    }

    destination->flags = 0;
    destination->type = 1;
    s->top = destination + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_base_istable

// @f4 0x141a38220
namespace ns_hkbInternal_hks_base_unpack {
namespace hkbInternal {

struct lua_State;

struct HksObject {
	int type;
	char pad[0xc];
};

namespace hks {
struct CallStack {
	void growApiStack(hkbInternal::lua_State*, int);
};
}

struct lua_State {
	char pad0[0x18];
	hks::CallStack callStack;
	char pad1[0x2f];
	HksObject* top;
	const HksObject* base;
	HksObject* limit;
};

void hksL_checktable(lua_State*, int);
int luaL_optinteger(lua_State*, int, int);
size_t hks_obj_objlen(lua_State*, const HksObject*);
int luaL_error(lua_State*, const char*, ...);
void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);

inline int objlen_at_base(lua_State* s)
{
	if (s->base >= s->top)
		return 0;
	return (int)hks_obj_objlen(s, s->base);
}

namespace hks {

// src: PC_PDB_2019 0x141a38220
int base_unpack(hkbInternal::lua_State* s)
{
	hksL_checktable(s, 1);
	int i = luaL_optinteger(s, 2, 1);
	int j = luaL_optinteger(s, 3, objlen_at_base(s));
	if (i > j)
		return 0;
	int n = j - i + 1;
	if (n > 0) {
		if (s->top + n > s->limit)
			s->callStack.growApiStack(s, n);
		while (i <= j) {
			HksObject* top = s->top;
			hks_obj_rawgeti(s, s->base, i, top);
			s->top = top + 1;
			++i;
		}
		return n;
	}
	return luaL_error(s, "too many results to unpack");
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_base_unpack

// @f4 0x141a38330
namespace ns_hkbInternal_hks_base_assert {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    void* m48; // +0x48
    Object2* m50; // +0x50
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};

int hkbInternal_hks_debugbreakpoint(void*, void*);
void* hkbInternal_luaL_checkany(void*, int);
__int64 hkbInternal_luaL_error(void*, void*);
void* hkbInternal_luaL_optlstring(void*, int, const char*, int);

__int64 hkbInternal_hks_base_assert(Object* apArg1)
{
    int value2;
    void* result;
    void* result2;
    int result3;
    result = hkbInternal_luaL_checkany(apArg1, 1);
    if ((void*)apArg1->m50 < (void*)apArg1->m48)
    {
        if ((apArg1->m50->m0 & 0xf) != 0)
        {
            if (!((apArg1->m50->m0 & 0xf) == 1 && apArg1->m50->m8 == 0))
            {
                value2 = 1;
                goto L_3b;
            }
        }
    }
    value2 = 0;
    L_3b: ;
    result2 = hkbInternal_luaL_optlstring(apArg1, 0 + 2, "assertion failed", 0);
    if (value2 == 0)
    {
        result3 = hkbInternal_hks_debugbreakpoint(apArg1, result2);
        if (result3 == 0)
        {
            return hkbInternal_luaL_error(apArg1, result2);
        }
    }
    return ((uint8_t*)apArg1->m48 - (uint8_t*)apArg1->m50) >> 4;
}
}   // namespace ns_hkbInternal_hks_base_assert

// @f4 0x141a38580
namespace ns_hkbInternal_hks_base_tostring {
extern uint64_t hkbInternal_luaL_callmeta(uint64_t, uint64_t, uint64_t);
extern void hkbInternal_luaL_checkany(uint64_t, uint64_t);
extern void hkbInternal_hksL_tostring(uint64_t, uint64_t);

uint64_t hkbInternal_hks_base_tostring(int64_t argument1)
{
  int value1;
  uint32_t *value2;
  uint32_t *value3;

  hkbInternal_luaL_checkany((uint64_t)(argument1), (uint64_t)(1));
  value3 = (uint32_t *)(*(int64_t *)(argument1 + 0x50) + 0x10);
  for (value2 = *(uint32_t **)(argument1 + 0x48); value2 < value3; value2 = value2 + 4) {
    *value2 = 0;
  }
  *(uint32_t **)(argument1 + 0x48) = value3;
  value1 = (int)hkbInternal_luaL_callmeta((uint64_t)(argument1), (uint64_t)(1), (uint64_t)("__tostring"));
  if (value1 == 0) {
    hkbInternal_hksL_tostring((uint64_t)(argument1), (uint64_t)(1));
  }
  return 1;
}
}   // namespace ns_hkbInternal_hks_base_tostring

// @f4 0x141a38600
namespace ns_hkbInternal_hks_base_rawequal {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    void* m48;
    Object2* m50;
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

int hkbInternal_hks_obj_rawequal(void*, void*, void*);
void hkbInternal_luaL_checkany(void*, int);

int hkbInternal_hks_base_rawequal(Object* apArg1)
{
    hkbInternal_luaL_checkany(apArg1, 1);
    hkbInternal_luaL_checkany(apArg1, 2);
    int value3;
    void* value4;
    if ((void*)apArg1->m50 < (void*)apArg1->m48)
    {
        value3 = 0;
        value4 = apArg1->m50;
    }
    else
    {
        value3 = 1;
        value4 = 0;
    }
    void* value5;
    int value6;
    if ((void*)&apArg1->m50->m10 < (void*)apArg1->m48)
    {
        value5 = &apArg1->m50->m10;
        value6 = 0;
    }
    else
    {
        value6 = 1;
        value5 = 0;
    }
    int value9;
    Object3* value10;
    if (value3 == 0 && value6 == 0)
    {
        void* value7 = apArg1->m48;
        int result3 = hkbInternal_hks_obj_rawequal(apArg1, value4, value5);
        value9 = result3;
        value10 = (Object3*)value7;
    }
    else
    {
        value9 = 0;
        value10 = (Object3*)apArg1->m48;
    }
    (&value10->m0)[0] = 1;
    value10->m8 = (value9 != 0);
    apArg1->m48 = &value10->m10;
    return 1;
}
}   // namespace ns_hkbInternal_hks_base_rawequal

// @f4 0x141a386b0
namespace ns_hkbInternal_hks_base_rawget {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

struct lua_State
{
    char header[0x18];
    char callStack[0x30];
    ApiStack m_apistack;
};

void hksL_checktable(lua_State* s, int narg);
void luaL_checkany(lua_State* s, int narg);
void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

namespace hks {

// src: PC_PDB_2019 0x141a386b0
int base_rawget(lua_State* s)
{
    hksL_checktable(s, 1);
    luaL_checkany(s, 2);
    HksObject* newTop = s->m_apistack.base + 2;
    for (HksObject* p = s->m_apistack.top; p < newTop; ++p)
        p->t = 0;
    s->m_apistack.top = newTop;
    hks_obj_rawget(s, s->m_apistack.base, newTop - 1, newTop - 1);
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_base_rawget

// @f4 0x141a38720
namespace ns_hkbInternal_hks_base_rawset {
struct Node
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t* unk48;
    uint8_t* unk50;
};

void hkbInternal_hksL_checktable(Node* node, int value);
void hkbInternal_luaL_checkany(Node* node, int value);
void hkbInternal_hks_obj_rawset(Node* node, uint8_t* a, uint8_t* b, uint8_t* c);

int hkbInternal_hks_base_rawset(Node* node)
{
    hkbInternal_hksL_checktable(node, 1);
    hkbInternal_luaL_checkany(node, 2);
    hkbInternal_luaL_checkany(node, 3);

    uint8_t* end = node->unk50 + 0x30;
    uint8_t* cur = node->unk48;
    if (cur < end) {
        do {
            *(uint32_t*)cur = 0;
            cur += 0x10;
        } while (cur < end);
    }

    uint8_t* c = end - 0x10;
    uint8_t* b = end - 0x20;
    node->unk48 = end;
    uint8_t* a = end - 0x30;
    hkbInternal_hks_obj_rawset(node, a, b, c);
    node->unk48 -= 0x20;
    return 0;
}
}   // namespace ns_hkbInternal_hks_base_rawset

// @f4 0x141a387a0
namespace ns_hkbInternal_hks_base_select {
extern const char string_1822[];

extern "C" void hkbInternal_luaL_checkany(void* s, int n);
extern "C" int hkbInternal_hks_obj_isnumber(void* s, const void* obj);
extern "C" float hkbInternal_hks_obj_tonumber(void* s, const void* obj);
extern "C" int hkbInternal_luaL_error(void* s, const char* message);

namespace hkbInternal {
namespace hks {

struct HksStackValue
{
    uint32_t type;
    uint8_t pad04[4];
    float number;
    uint8_t pad0c[4];
};

struct HksState
{
    uint8_t pad00[0x48];
    HksStackValue* top;
    HksStackValue* base;
};

// src: PC_PDB_2019 0x141a387a0
int base_select(void* s)
{
    HksState* state = (HksState*)s;
    int count = (int)(((uint8_t*)state->top - (uint8_t*)state->base) >> 4);

    hkbInternal_luaL_checkany(s, 1);

    if (state->base < state->top && hkbInternal_hks_obj_isnumber(s, state->base) != 0)
    {
        float value;
        if (state->base >= state->top)
            value = 0.0f;
        else
            value = hkbInternal_hks_obj_tonumber(s, state->base);

        int index = (int)value;
        if (index < 0)
            index += count;

        if (index <= 0)
            return hkbInternal_luaL_error(s, string_1822);

        int remaining = count - index;
        return remaining > 0 ? remaining : 0;
    }

    HksStackValue* slot = state->top;
    int typeValue = count - 1;
    slot->type = 3;
    slot->number = (float)typeValue;
    state->top = slot + 1;
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_base_select

// @f4 0x141a38870
namespace ns_hkbInternal_hks_registerGlobalFunctionWithClosure {
typedef uint64_t vfunc_t(...);

namespace hkbInternal {
struct HksObject;
struct lua_State;
}
namespace hkbInternal { void hks_obj_settable(hkbInternal::lua_State *, hkbInternal::HksObject const *, hkbInternal::HksObject const *, hkbInternal::HksObject const *); }
namespace hkbInternal { void hksi_lua_pushlstring(hkbInternal::lua_State *, char const *, unsigned __int64); }
void hkbInternal_hks_registerGlobalFunctionWithClosure(uint8_t *a1,vfunc_t *a2,char *a3, vfunc_t *a4,char *a5);

void hkbInternal_hks_pushcclosure(uint8_t *, vfunc_t *, int, char *, int, int);

void hkbInternal_hks_registerGlobalFunctionWithClosure(uint8_t *a1,vfunc_t *a2,char *a3, vfunc_t *a4,char *a5)
{
    uint32_t *v1;
    uint64_t _Var2;

    if (a3 == (char *)0x0) {
        v1 = *(uint32_t **)(a1 + 0x48);
        *v1 = 0;
        *(uint32_t **)(a1 + 0x48) = v1 + 4;
    }
    else {
        _Var2 = strlen(a3);
        hkbInternal::hksi_lua_pushlstring((hkbInternal::lua_State *)(a1), (char const *)(a3), _Var2);
    }
    hkbInternal_hks_pushcclosure(a1,a4,0,a5,1,0);
    hkbInternal_hks_pushcclosure(a1,a2,1,a3,1,0);
    hkbInternal::hks_obj_settable((hkbInternal::lua_State *)(a1), (hkbInternal::HksObject const *)((uint8_t *)(a1 + 0x70)), (hkbInternal::HksObject const *)((uint8_t *)(*(int64_t *)(a1 + 0x48) + -0x20)), (hkbInternal::HksObject const *)((uint8_t *)(*(int64_t *)(a1 + 0x48) + -0x10)));
    *(int64_t *)(a1 + 0x48) = *(int64_t *)(a1 + 0x48) + -0x20;
    return;
}
}   // namespace ns_hkbInternal_hks_registerGlobalFunctionWithClosure

// @f4 0x141a38950
namespace ns_hkbInternal_hks_coroutine_create {
// hkbInternal::hks::coroutine_create (lib-coroutine.cpp), ref: Lua 5.1.5 lbaselib.c luaB_cocreate (MIT), the base of Havok Script
namespace hkbInternal {
    struct lua_State;
    struct HksObject { unsigned int t; unsigned int pad; unsigned __int64 v; };
    struct ApiStack { HksObject* top; HksObject* base; HksObject* alloc_top; HksObject* bottom; };
    struct lua_State { char pad[0x48]; ApiStack m_apistack; };
    void luaL_argcheck(hkbInternal::lua_State * s, int cond, int narg, const char * extramsg);
    lua_State* lua_newthread(lua_State * s);
}
namespace hkbInternal { namespace hks {

inline bool hkl_isfunction(lua_State* L, int idx)
{
    HksObject* o = L->m_apistack.base + (idx - 1);
    if (o >= L->m_apistack.top) return false;
    if ((o->t & 0xf) - 9u > 1u) return false;
    return true;
}

inline bool hkl_iscfunction(lua_State* L, int idx)
{
    HksObject* o = L->m_apistack.base + (idx - 1);
    if (o >= L->m_apistack.top) return false;
    if ((o->t & 0xf) == 10) return true;
    return false;
}

int coroutine_create(lua_State* s)
{
    luaL_argcheck(s,
        hkl_isfunction(s, 1) && !hkl_iscfunction(s, 1),
        1, "Lua function expected");
    lua_State* nl = lua_newthread(s);
    HksObject* t = s->m_apistack.top;
    *t = *s->m_apistack.base;
    HksObject* n = t + 1;
    s->m_apistack.top = n;
    if (s != nl) {
        *nl->m_apistack.top++ = *(n - 1);
        --s->m_apistack.top;
    }
    return 1;
}
}}
}   // namespace ns_hkbInternal_hks_coroutine_create

// @f4 0x141a38a00
namespace ns_hkbInternal_hks_coroutine_resume_helper {
namespace hkbInternal {

struct HksObject {
    long long a;
    long long b;
};

struct lua_State;

namespace hks {

struct CallStack {
    char m_pad[0x30];
    void growApiStack(lua_State* s, int n);
};

int coroutine_resume_helper(lua_State* s, lua_State* co, int narg);

}  // namespace hks

struct lua_State {
    char m_header[0x18];
    hks::CallStack m_callStack;
    HksObject* m_top;
    HksObject* m_bottom;
    HksObject* m_max;
    HksObject* m_base;
    char m_pad[0xc0 - 0x68];
    int m_status;
};

int lua_resume(lua_State* L, int narg);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks {

// src: PC_PDB_2019 0x141a38a00
int coroutine_resume_helper(lua_State* s, lua_State* co, int narg)
{
    if (narg > 0 && co->m_top + (long long)narg > co->m_max)
        co->m_callStack.growApiStack(co, narg);

    if (co->m_status == 2) {
        hksi_lua_pushlstring(s, "cannot resume running coroutine", 31);
        return -1;
    }
    if (co->m_status == 4 || (co->m_status == 1 && (int)(co->m_top - co->m_bottom) == 0)) {
        hksi_lua_pushlstring(s, "cannot resume a dead coroutine", 30);
        return -1;
    }
    if (s != co) {
        HksObject* from = s->m_top - narg;
        HksObject* to = co->m_top;
        for (long long i = narg; i != 0; i--) {
            *to++ = *from++;
        }
        co->m_top += narg;
        s->m_top -= narg;
    }
    int status = lua_resume(co, narg);
    if ((status + 2) & ~2) {
        if (co != s) {
            HksObject* src = co->m_top;
            HksObject* dst = s->m_top;
            *dst = src[-1];
            s->m_top++;
            co->m_top--;
        }
        return -1;
    }
    int nres = (int)(co->m_top - co->m_bottom);
    if (narg > 0 && s->m_top + narg > s->m_max)
        s->m_callStack.growApiStack(s, narg);
    if (co != s) {
        HksObject* from = co->m_top - nres;
        HksObject* to = s->m_top;
        for (long long i = nres; i != 0; i--) {
            *to++ = *from++;
        }
        s->m_top += nres;
        co->m_top -= nres;
    }
    return nres;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_coroutine_resume_helper

// @f4 0x141a38be0
namespace ns_hkbInternal_hks_coroutine_resume {
namespace hkbInternal
{
union HksValue
{
    void* ptr;
    int b;
    float n;
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct HksGlobal;
struct hksInstruction;

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

enum { TBOOLEAN = 1, TTHREAD = 8 };

void luaL_argcheck(lua_State* s, int cond, int narg, const char* msg);   // src: PC_PDB_2019 0x141a0f440
// src: PC_PDB_2019 0x141a519b0 (body equal to the game out-of-line copy)
inline void hksi_lua_insert(lua_State* s, int idx)
{
    HksObject* top = s->m_apistack.top;
    const int n = idx > 0 ? static_cast<int>(top - s->m_apistack.base) - idx + 1 : -idx;
    const HksObject tmp = top[-1];
    for (int i = 1; i < n; ++i)
        top[-i] = top[-i - 1];
    *(top - n) = tmp;
    s->m_apistack.top = top;
}

namespace hks
{
int coroutine_resume_helper(lua_State* s, lua_State* co, int narg);       // src: PC_PDB_2019 0x141a38a00

// src: PC_PDB_2019 0x141a38be0
int coroutine_resume(lua_State* s)
{
    HksObject* base = s->m_apistack.base;
    lua_State* co;
    if (base < s->m_apistack.top && (base->t & 0xf) == TTHREAD)
        co = static_cast<lua_State*>(base->v.ptr);
    else
        co = 0;
    luaL_argcheck(s, co != 0, 1, "a thread expected");
    const int r = coroutine_resume_helper(s, co, static_cast<int>(s->m_apistack.top - s->m_apistack.base) - 1);
    if (r < 0)
    {
        HksObject* top = s->m_apistack.top;
        top->t = TBOOLEAN;
        top->v.b = 0;
        s->m_apistack.top = top + 1;
        hksi_lua_insert(s, -2);
        return 2;
    }
    HksObject* top = s->m_apistack.top;
    top->t = TBOOLEAN;
    top->v.b = 1;
    s->m_apistack.top = top + 1;
    hksi_lua_insert(s, -1 - r);
    return r + 1;
}
}
}
}   // namespace ns_hkbInternal_hks_coroutine_resume

// @f4 0x141a38cd0
namespace ns_hkbInternal_hks_coroutine_running {
struct Node200
{
    char pad[0x200];
    void* owner;
};

struct StackEntry
{
    int state;
    char pad[4];
    void* owner;
};

struct StackOwner
{
    char pad0[0x10];
    Node200* node;
    char pad1[0x30];
    StackEntry* current;
};

int hkbInternal_hks_coroutine_running(StackOwner* self)
{
    StackEntry* entry = self->current;
    entry->owner = self;
    entry->state = 8;
    Node200* node = self->node;
    int eq = 0;
    eq = (node->owner == self);
    StackEntry* next = entry + 1;
    self->current = next;
    if (eq)
    {
        entry = next - 1;
        entry->state = 0;
        self->current = entry + 1;
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_coroutine_running

// @f4 0x141a38d20
namespace ns_hkbInternal_hks_threadGetStatus {
struct ThreadState
{
    uint8_t unk00[0x48];
    uint64_t unk48;
    uint64_t unk50;
    uint8_t unk58[0xc0 - 0x58];
    uint32_t state;
};

const char* hkbInternal_hks_threadGetStatus(const void* self, ThreadState* thread)
{
    if (self == thread)
        return "running";

    switch (thread->state)
    {
    case 1:
    {
        int64_t diff = (int64_t)(thread->unk48 - thread->unk50);
        const char* dead = "dead";
        const char* suspended = "suspended";
        return (int)(diff >> 4) != 0 ? suspended : dead;
    }
    case 2:
        return "normal";
    case 3:
        return "suspended";
    case 4:
        return "dead";
    default:
        return 0;
    }
}
}   // namespace ns_hkbInternal_hks_threadGetStatus

// @f4 0x141a38d90
namespace ns_hkbInternal_hks_coroutine_status {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

struct lua_State
{
    char header[0x18];
    char callStack[0x30];
    ApiStack m_apistack;
};

void luaL_checktype(lua_State* s, int narg, int t);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks {

const char* threadGetStatus(lua_State* s, lua_State* thread);

inline lua_State* tothread(lua_State* s, int idx)
{
    HksObject* o = s->m_apistack.base + (idx - 1);
    if (o >= s->m_apistack.top)
        return 0;
    return (o->t & 0xf) == 8 ? (lua_State*)o->value : 0;
}

// src: PC_PDB_2019 0x141a38d90
int coroutine_status(lua_State* s)
{
    luaL_checktype(s, 1, 8);
    lua_State* co = tothread(s, 1);
    HksObject* top = s->m_apistack.top;
    const char* status = threadGetStatus(s, co);
    if (!status)
    {
        HksObject* next = top + 1;
        top->t = 0;
        s->m_apistack.top = next;
        return 1;
    }
    hksi_lua_pushlstring(s, status, strlen(status));
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_coroutine_status

// @f4 0x141a38e20
namespace ns_hkbInternal_hks_wrap_resume {
namespace hkbInternal {
    struct lua_State;

    struct TValue {
        uint32_t tt;
        union {
            void* ptr;
            lua_State* thread;
            struct Closure* closure;
        } v;
    };

    struct Closure {
        uint8_t pad[0x30];
        TValue upvalue;
    };

    struct lua_State {
        uint8_t pad[0x48];
        TValue* top;
        TValue* base;
    };
}

int hkbInternal_hks_coroutine_resume_helper(hkbInternal::lua_State* s, hkbInternal::lua_State* co, ptrdiff_t narg);
void hkbInternal_lua_error(hkbInternal::lua_State* s);

namespace hkbInternal {
    namespace hks {
        // src: PC_PDB_2019 0x141a38e20
        int wrap_resume(lua_State* s) {
            TValue* base = s->base;
            TValue& upval = base[-1].v.closure->upvalue;
            lua_State* co = ((upval.tt & 0xf) == 8) ? upval.v.thread : nullptr;
            int res = hkbInternal_hks_coroutine_resume_helper(s, co, s->top - base);
            if (res < 0) {
                hkbInternal_lua_error(s);
            }
            return res;
        }
    }
}
}   // namespace ns_hkbInternal_hks_wrap_resume

// @f4 0x141a38e80
namespace ns_hkbInternal_hks_coroutine_wrap {
struct InterpreterContext
{
    uint64_t unk00;
};

extern const char string_1824[];

extern "C" void hkbInternal_hks_coroutine_create(InterpreterContext* context);
extern "C" void hkbInternal_hks_wrap_resume();
extern "C" void hkbInternal_hks_pushcclosure(InterpreterContext* context, void (*callback)(), uint32_t count, const char* name, uint32_t unk20, uint32_t unk28);

int hkbInternal_hks_coroutine_wrap(InterpreterContext* context)
{
    hkbInternal_hks_coroutine_create(context);
    hkbInternal_hks_pushcclosure(context, hkbInternal_hks_wrap_resume, 1, string_1824, 1, 0);
    return 1;
}
}   // namespace ns_hkbInternal_hks_coroutine_wrap

// @f4 0x141a38ed0
namespace ns_hkbInternal_hks_coroutine_yield {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct StackValue
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stackTop;
    StackValue* stackBottom;
};

int hkbInternal_lua_yield(lua_State* state, int64_t count);

int hkbInternal_hks_coroutine_yield(lua_State* state)
{
    return hkbInternal_lua_yield(state, state->stackTop - state->stackBottom);
}
}   // namespace ns_hkbInternal_hks_coroutine_yield

// @f4 0x141a38ef0
namespace ns_hkbInternal_hks_coroutine_setname {
struct State;

struct Slot
{
    uint32_t tag;
    uint32_t unk04;
    State* coroutine;
};

struct State
{
    uint8_t unk00[0x48];
    Slot* end;
    Slot* position;
};

const char* hkbInternal_luaL_checklstring(State* state, int index, uint64_t* length);
void hkbInternal_hks_setname(State* state, const char* name);

int hkbInternal_hks_coroutine_setname(State* state)
{
    State* coroutine = state;

    if (state->position < state->end && (state->position->tag & 0xf) == 8) {
        Slot* position = state->position;
        Slot* end = state->end;

        if (!(position >= end) && (position->tag & 0xf) == 8)
            coroutine = position->coroutine;
        else
            coroutine = 0;

        int offset = -(int)(end - position);
        for (; offset < 0; ++offset)
            end[offset] = end[offset + 1];

        state->end = end - 1;
    }

    const char* name = hkbInternal_luaL_checklstring(state, -1, 0);
    hkbInternal_hks_setname(coroutine, name);
    return 0;
}
}   // namespace ns_hkbInternal_hks_coroutine_setname

// @f4 0x141a38fa0
namespace ns_hkbInternal_hks_coroutine_getname {
namespace hkbInternal {
struct lua_State;
struct TValue {
    union {
        int tt;
        unsigned char type;
    };
    lua_State* thread;
};
struct lua_State {
    char header[0x48];
    TValue* top;
    TValue* base;
};
const char* hks_getname(lua_State* s);
void luaL_argcheck(lua_State* s, int cond, int arg, const char* msg);
void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned long long len);

namespace hks {
// src: PC_PDB_2019 0x141a38fa0
int coroutine_getname(lua_State* s)
{
    lua_State* co = s;
    if ((int)(s->top - s->base) > 0) {
        TValue* o = s->base;
        luaL_argcheck(s, o >= s->top ? 0 : (o->type & 0xf) == 8, 1, "coroutine expected");
        o = s->base;
        TValue* top = s->top;
        co = (o < top && (o->tt & 0xf) == 8) ? o->thread : 0;
        long long idx = -(int)(top - o);
        for (long long i = idx; i < 0; i++)
            top[i] = top[i + 1];
        s->top = top - 1;
    }
    const char* name = hks_getname(co);
    if (!name) {
        TValue* t = s->top;
        t->tt = 0;
        s->top = t + 1;
        return 1;
    }
    hksi_lua_pushlstring(s, name, strlen(name));
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_coroutine_getname

// @f4 0x141a3d030
namespace ns_hkbInternal_hks_os_exit {
namespace hkbInternal
{
    struct lua_State;
}

int hkbInternal_luaL_optinteger(hkbInternal::lua_State* L, int arg, int fallback);

extern "C" __declspec(dllimport) __declspec(noreturn) void exit(int code);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3d030
int os_exit(hkbInternal::lua_State* L)
{
    int code = hkbInternal_luaL_optinteger(L, 1, 1);
    exit(code);
}

} }
}   // namespace ns_hkbInternal_hks_os_exit

// @f4 0x141a3d050
namespace ns_hkbInternal_hks_os_remove {
struct Object {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Object* begin;
    Object* end;
};

void* hkbInternal_luaL_checklstring(State* state, uint32_t index, uint32_t unused);
int hkbInternal_hksf_remove(void* handle);
void hkbInternal_hks_pushstrerror(State* state, void* handle);

int hkbInternal_hks_os_remove(State* state)
{
    void* handle = hkbInternal_luaL_checklstring(state, 1, 0);
    if (hkbInternal_hksf_remove(handle)) {
        Object* begin = state->begin;
        Object* end = state->end;
        while (begin < end) {
            begin->unk00 = 0;
            begin += 1;
        }
        end->unk00 = 0;
        state->begin = end + 1;
        hkbInternal_hks_pushstrerror(state, handle);
        return 3;
    }
    Object* begin = state->begin;
    Object* end = state->end;
    while (begin < end) {
        begin->unk00 = 0;
        begin += 1;
    }
    end->unk08 = 1;
    end->unk00 = 1;
    state->begin = end + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_os_remove

// @f4 0x141a3d110
namespace ns_hkbInternal_hks_os_rename {
struct LuaState
{
    uint8_t pad0[0x48];
    void* m48;
    void* m50;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

void* hkbInternal_luaL_checklstring(void*, int, int) throw();
int hkbInternal_hksf_rename(void*, void*) throw();
void hkbInternal_hks_pushstrerror(LuaState*, char const*) throw();

int hkbInternal_hks_os_rename(LuaState* s)
{
    char const* from = (char const*)hkbInternal_luaL_checklstring(s, 0 + 1, 0);
    char const* to = (char const*)hkbInternal_luaL_checklstring(s, 0 + 2, 0);
    int result3 = hkbInternal_hksf_rename((void*)from, (void*)to);
    if (result3 != 0)
    {
        void* cur = s->m48;
        void* end = s->m50;
        if ((uint8_t*)cur < (uint8_t*)end)
        {
            do
            {
                *(int*)cur = 0;
                cur = (uint8_t*)cur + 0x10;
            } while ((uint8_t*)cur < (uint8_t*)end);
        }
        *(int*)end = 0;
        s->m48 = (uint8_t*)end + 0x10;
        hkbInternal_hks_pushstrerror(s, from);
        return 3;
    }
    void* cur2 = s->m48;
    void* end2 = s->m50;
    if ((uint8_t*)cur2 < (uint8_t*)end2)
    {
        do
        {
            *(int*)cur2 = 0;
            cur2 = (uint8_t*)cur2 + 0x10;
        } while ((uint8_t*)cur2 < (uint8_t*)end2);
    }
    Object3* value12 = (Object3*)end2;
    Object3* next = (Object3*)((uint8_t*)end2 + 0x10);
    value12->m8 = 1;
    value12->m0 = 1;
    s->m48 = next;
    return 1;
}
}   // namespace ns_hkbInternal_hks_os_rename

// @f4 0x141a3d1e0
namespace ns_hkbInternal_hks_settimetable {
// src: PC_PDB_2019 0x141a3d1e0

// The Lua field-setting routine this helper tail-calls; the key is passed as a pointer-sized value.
void hkbInternal_hksi_lua_setfield(void* s, int tableIndex, void* key);

// The script state's stack: a small header, then the write cursor at +0x48.
struct ScriptState
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* m_cursor;  // 48
};

// A stack entry: the type tag at 0, an unknown dword at 4, and the value at 8.
struct StackEntry
{
    int m_type;  // 00
    int m_padding;  // 04
    float m_value;  // 08
    int m_trailingPadding;  // 0c
};

// Sets a named field on a timetable: pushes an integer type tag (3) and the value converted
// from int to float, then delegates to the Lua field setter.
void hks_settimetable(ScriptState* s, void* key, int value)
{
    StackEntry* entry = (StackEntry*)s->m_cursor;
    entry->m_type = 3;
    entry->m_value = (float)value;
    s->m_cursor = entry + 1;
    hkbInternal_hksi_lua_setfield(s, -2, key);
}
}   // namespace ns_hkbInternal_hks_settimetable

// @f4 0x141a3d220
namespace ns_hkbInternal_hks_os_date {
namespace hkbInternal {

struct HksObject {
    int m_type;
    int m_pad0;
    int m_value;
    int m_pad1;
};

struct ApiStack {
    HksObject* m_top;
};

struct lua_State {
    char m_pad0[0x48];
    ApiStack m_apistack;
};

const char* __cdecl luaL_optlstring(lua_State* L, int n, const char* def, size_t* len);
int __cdecl luaL_optinteger(lua_State* L, int n, int def);
void __cdecl hksi_lua_pushlstring(lua_State* L, const char* s, size_t len);
void __cdecl hksi_lua_setfield(lua_State* L, int idx, const char* name);

} // namespace hkbInternal

extern "C" {
void hkbInternal_lua_createtable(hkbInternal::lua_State* L, int narr, int nrec);
void hkbInternal_hks_settimetable(hkbInternal::lua_State* L, const char* name, int value);
}

namespace hkbInternal {
namespace hks {

static inline void pushBoolean(lua_State* L, int value) {
    HksObject* top = L->m_apistack.m_top;
    top->m_value = value;
    top->m_type = 1;
    L->m_apistack.m_top = top + 1;
}

// src: PC_PDB_2019 0x141a3d220
int os_date(lua_State* s) {
    const char* strtime = luaL_optlstring(s, 1, "", NULL);
    __time64_t timer = (__time64_t)luaL_optinteger(s, 2, -1);
    if (timer == (__time64_t)-1)
        timer = _time64(NULL);

    struct tm gtnp;
    if (*strtime == '!') {
        ++strtime;
        _gmtime64_s(&gtnp, &timer);
    } else {
        _localtime64_s(&gtnp, &timer);
    }

    if (*strtime == 0) {
        strtime = "%c";
    } else if (*strtime == '*' && strtime[1] == 't' && strtime[2] == 0) {
        hkbInternal_lua_createtable(s, 10, 1);
        hkbInternal_hks_settimetable(s, "year", gtnp.tm_year + 1900);
        hkbInternal_hks_settimetable(s, "month", gtnp.tm_mon + 1);
        hkbInternal_hks_settimetable(s, "day", gtnp.tm_mday);
        hkbInternal_hks_settimetable(s, "hour", gtnp.tm_hour);
        hkbInternal_hks_settimetable(s, "min", gtnp.tm_min);
        hkbInternal_hks_settimetable(s, "sec", gtnp.tm_sec);
        hkbInternal_hks_settimetable(s, "wday", gtnp.tm_wday + 1);
        hkbInternal_hks_settimetable(s, "yday", gtnp.tm_yday + 1);
        int isdst = gtnp.tm_isdst;
        if (isdst >= 0) {
            pushBoolean(s, isdst > 0);
            hksi_lua_setfield(s, -2, "isdst");
        }
        return 1;
    }

    char buff[1024];
    if (strftime(buff, sizeof(buff), strtime, &gtnp)) {
        hksi_lua_pushlstring(s, buff, strlen(buff));
    } else {
        HksObject* top = s->m_apistack.m_top;
        top->m_type = 0;
        ++top;
        s->m_apistack.m_top = top;
    }
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_os_date

// @f4 0x141a3d430
namespace ns_hkbInternal_hks_gettimetablefield {
namespace hkbInternal
{

// src: Reasoned layout from the script object tag and value.
enum HksObjectType : uint32_t
{
    HKS_TNIL = 0,
    HKS_TYPE_MASK = 0xf
};

struct HksObject
{
    HksObjectType type;
    union
    {
        float number;
        void* pointer;
    } value;
};

namespace hks
{

// src: Reasoned layouts for the script state's allocation header and stacks.
struct ChunkHeader
{
    uint32_t flags;
    uint32_t size;
    ChunkHeader* next;
};

struct HksGlobal;
struct hksInstruction;

class CallStack
{
    struct ActivationRecord;

    ActivationRecord* records;
    ActivationRecord* lastRecord;
    ActivationRecord* current;
    const hksInstruction* currentLuaPC;
    const hksInstruction* hookReturnAddress;
    int hookLevel;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* allocTop;
    HksObject* bottom;

    HksObject* adjustTop(ptrdiff_t offset)
    {
        return top += offset;
    }

    void pushAt(HksObject* slot, const HksObject& value)
    {
        *slot++ = value;
        top = slot;
    }
};

}

struct lua_State
{
    hks::ChunkHeader chunkHeader;
    hks::HksGlobal* global;
    hks::CallStack callStack;
    hks::ApiStack apiStack;
};

static_assert(sizeof(HksObject) == 0x10, "Script stack entry size");
static_assert(offsetof(lua_State, apiStack) == 0x48, "Script API stack offset");

// src: PC_PDB_2019 0x141a52750
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t length);
// src: PC_PDB_2019 0x141a0b680
HksObject hks_obj_getfield(lua_State* s, HksObject table, HksObject key);
// src: PC_PDB_2019 0x141a0ac20
int hks_obj_isnumber(lua_State* s, const HksObject* object);
// src: PC_PDB_2019 0x141a0ace0
float hks_obj_tonumber(lua_State* s, const HksObject* object);
// src: PC_PDB_2019 0x141a0f9b0
int luaL_error(lua_State* s, const char* format, ...);

namespace hks
{

// src: Reasoned names for the script API's stack operations.
// Q14: Keep the availability predicate separate from the numeric check.
inline bool hasValueOnTop(lua_State* s)
{
    const HksObject* top = s->apiStack.top - 1;
    return top >= s->apiStack.base && (top->type & HKS_TYPE_MASK) != HKS_TNIL;
}

inline int isNumberOnTop(lua_State* s)
{
    const HksObject* top = s->apiStack.top - 1;
    if (!hasValueOnTop(s))
        return 0;
    return top >= s->apiStack.base ? hks_obj_isnumber(s, top) : 0;
}

inline float toNumberOnTop(lua_State* s)
{
    HksObject* top = s->apiStack.top - 1;
    if (top < s->apiStack.base)
        return 0.0f;
    return hks_obj_tonumber(s, top);
}

// src: PC_PDB_2019 0x141a3d430
int gettimetablefield(lua_State* s, const char* k, int optional, int defau)
{
    HksObject table = *s->apiStack.base;
    if (k == nullptr)
    {
        HksObject* top = s->apiStack.top;
        (top++)->type = HKS_TNIL;
        s->apiStack.top = top;
    }
    else
    {
        hksi_lua_pushlstring(s, k, strlen(k));
    }

    HksObject key = s->apiStack.top[-1];
    HksObject field = hks_obj_getfield(s, table, key);
    s->apiStack.pushAt(s->apiStack.adjustTop(-1), field);

    if (!optional && !isNumberOnTop(s))
        return luaL_error(s, "%s must be in the table", k);

    if (isNumberOnTop(s))
        defau = static_cast<int>(toNumberOnTop(s));
    --s->apiStack.top;
    return defau;
}

}
}
}   // namespace ns_hkbInternal_hks_gettimetablefield

// @f4 0x141a3d580
namespace ns_hkbInternal_hks_os_time {
namespace hkbInternal {
struct HksObject {
  int type;
  union {
    void *pointer;
    float number;
    int boolean;
  } value;
  int truth() const {
    unsigned t = type & 15;
    return t && (t != 1 || value.boolean != 0);
  }
};
struct lua_State {
  char stateHeader[0x48];
  HksObject *top;
  HksObject *base;
  int truth(int index) {
    HksObject *p = top + index;
    if (p < base)
      return 0;
    return p->truth();
  }
};
void hksL_checktable(lua_State *, int);
void hksi_lua_pushlstring(lua_State *, const char *, size_t);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
} // namespace hkbInternal
using namespace hkbInternal;
extern int hkbInternal_hks_gettimetablefield(lua_State *, const char *, int, int);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a3d580
int os_time(lua_State *s) {
  __time64_t result;
  if (static_cast<int>(s->top - s->base) == 0) {
    result = _time64(0);
  } else {
    struct tm time;
    hksL_checktable(s, 1);
    time.tm_year = hkbInternal_hks_gettimetablefield(s, "year", 0, 0) - 1900;
    time.tm_mon = hkbInternal_hks_gettimetablefield(s, "month", 0, 0) - 1;
    time.tm_mday = hkbInternal_hks_gettimetablefield(s, "day", 0, 0);
    time.tm_hour = hkbInternal_hks_gettimetablefield(s, "hour", 1, 0);
    time.tm_min = hkbInternal_hks_gettimetablefield(s, "min", 1, 0);
    time.tm_sec = hkbInternal_hks_gettimetablefield(s, "sec", 1, 0);
    HksObject table = *s->base;
    hksi_lua_pushlstring(s, "isdst", 5);
    HksObject field = hks_obj_getfield(s, table, s->top[-1]);
    HksObject *out = s->top;
    s->top = out - 1;
    out--;
    *out++ = field;
    s->top = out;
    HksObject *slot = s->top - 1;
    if (slot >= s->base && !(slot->type & 15))
      time.tm_isdst = -1;
    else
      time.tm_isdst = s->truth(-1);
    s->top = slot;
    result = _mktime64(&time);
    if (result == -1)
      return luaL_error(s,
                        "error in getting time for year(%d), month(%d), "
                        "day(%d), hours(%d), minute(%d), and second(%d)",
                        time.tm_year, time.tm_mon, time.tm_mday, time.tm_hour,
                        time.tm_min, time.tm_sec);
  }
  HksObject *out = s->top;
  out->type = 3;
  out->value.number = static_cast<float>(static_cast<int>(result));
  s->top = out + 1;
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_os_time

// @f4 0x141a3d7a0
namespace ns_hkbInternal_hks_os_difftime {
struct EvalContext;

struct Record {
    uint32_t kind;
    uint32_t unk04;
    float seconds;
    uint32_t unk0c;
};

struct Timeline {
    uint8_t unk00[0x48];
    Record* writeCursor;
    Record* usedEnd;
};

extern double (*imp_difftime64)(int64_t time1, int64_t time0);
int hkbInternal_luaL_checkinteger(EvalContext*,int);

int hkbInternal_hks_os_difftime(Timeline* timeline)
{
    int64_t endTime = hkbInternal_luaL_checkinteger((EvalContext*)timeline, 1);
    int64_t startTime = hkbInternal_luaL_checkinteger((EvalContext*)timeline, 2);

    Record* usedEnd = timeline->usedEnd;
    Record* cursor = timeline->writeCursor;
    while (cursor < usedEnd)
    {
        cursor->kind = 0;
        ++cursor;
    }
    timeline->writeCursor = usedEnd;

    float seconds = 0.0f;
    seconds = (float)imp_difftime64(endTime, startTime);
    Record* record = timeline->writeCursor;
    record->kind = 3;
    record->seconds = seconds;
    timeline->writeCursor = record + 1;

    return 1;
}
}   // namespace ns_hkbInternal_hks_os_difftime

// @f4 0x141a3d830
namespace ns_hkbInternal_hks_os_setlocale {
// src: PC_PDB_2019 0x141a3d830, hkbScriptInternal.obj
// ref: Lua 5.1.5 loslib.c os_setlocale (MIT), adapted for Havok Script (hkbInternal::hks)

namespace hkbInternal {

union HksValue
{
	void* ptr;
	float number;
	int boolean;
};

struct HksObject
{
	unsigned int t;
	HksValue v;
};

namespace hks {
struct ApiStack
{
	HksObject* top;
	HksObject* base;
	HksObject* __restrict alloc_top;
	HksObject* bottom;
};
}

struct lua_State
{
	char pad[0x48];
	hks::ApiStack m_apistack;
};

int luaL_checkoption(lua_State* s, int narg, char const * def, char const * const * const lst);
void luaL_checkany(lua_State* s, int narg);
int luaL_typerror(lua_State* s, int narg, const char* tname);
const char* hks_obj_tolstring(lua_State* s, HksObject* o, size_t* len);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

__forceinline const char* lua_tolstring(lua_State* s, int narg)
{
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top)
	{
		return NULL;
	}
	return hks_obj_tolstring(s, o, NULL);
}

__forceinline const char* luaL_checkstring(lua_State* s, int narg)
{
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top || ((o->t & 0xf) - 3u) > 1u)
	{
		luaL_typerror(s, narg, "string or nil");
		return NULL;
	}
	return lua_tolstring(s, narg);
}

__forceinline const char* luaL_optstring(lua_State* s, int narg, const char* def)
{
	if ((int)(s->m_apistack.top - s->m_apistack.base) == 0)
	{
		HksObject* t = s->m_apistack.top;
		t->t = 0;
		s->m_apistack.top = t + 1;
	}
	luaL_checkany(s, narg);
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top)
	{
		luaL_typerror(s, narg, "string or nil");
		return def;
	}
	if ((o->t & 0xf) == 0)
	{
		return def;
	}
	return luaL_checkstring(s, narg);
}

}

extern "C" __declspec(dllimport) char* setlocale(int category, const char* locale);
extern char const * const s_os_setlocale_categorynames[];
extern const int s_os_setlocale_categories[];

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3d830 hkbInternal::hks::os_setlocale
int os_setlocale(lua_State* s)
{
	const char* locale = NULL;
	int op = luaL_checkoption(s, 2, "all", s_os_setlocale_categorynames);
	locale = luaL_optstring(s, 1, locale);

	HksObject* t = s->m_apistack.top;
	HksObject* newTop = s->m_apistack.base;
	while (t < newTop)
	{
		t->t = 0;
		++t;
	}
	s->m_apistack.top = newTop;

	const char* res = setlocale(s_os_setlocale_categories[op], locale);
	if (res == NULL)
	{
		HksObject* t2 = s->m_apistack.top;
		t2->t = 0;
		s->m_apistack.top = t2 + 1;
	}
	else
	{
		hksi_lua_pushlstring(s, res, strlen(res));
	}
	return 1;
}

}}
}   // namespace ns_hkbInternal_hks_os_setlocale

// @f4 0x141a3d970
namespace ns_hkbInternal_hks_getPathString {
// Havok Script (hks) stack layouts as in the submitted siblings 0x141a3db00 / 0x141a3d580.
namespace hkbInternal {
struct HksObject {
    int t;
    union {
        void* pointer;
        double number;
        unsigned __int64 bits;
    } v;
};
struct lua_State {
    char stateHeader[72];
    HksObject *top, *base;
    char stackBounds[24];
    HksObject globals;   // 0x70
};
const char* luaL_checklstring(lua_State*, int, unsigned __int64*);
void hksi_lua_pushlstring(lua_State*, const char*, unsigned __int64);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
int luaL_error(lua_State*, const char*, ...);
}
using namespace hkbInternal;

// No PDB facts for this address: the package field reader of the hks package library (loadlib), written under its
// address name. The game inlines the hks getfield / type / pushstring / pop macros, so they are written out here.
const char* hkbInternal_hks_getPathString(lua_State* s, const char* fieldname)
{
    HksObject globals = s->globals;
    hksi_lua_pushlstring(s, "package", 7);
    {
        HksObject value = hks_obj_getfield(s, globals, s->top[-1]);
        HksObject* out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
    }
    if (!(s->top - 1 >= s->base && ((s->top[-1].t & 15) == 5 || (s->top[-1].t & 15) == 12)))
        luaL_error(s, "global 'package' should be a table");
    HksObject package = s->top[-1];
    if (!fieldname) {
        HksObject* out = s->top;
        out->t = 0;
        s->top = out + 1;
    } else
        hksi_lua_pushlstring(s, fieldname, strlen(fieldname));
    {
        HksObject value = hks_obj_getfield(s, package, s->top[-1]);
        HksObject* out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
    }
    const char* path = luaL_checklstring(s, -1, 0);
    s->top -= 2;
    return path;
}
}   // namespace ns_hkbInternal_hks_getPathString

// @f4 0x141a3dab0
namespace ns_hkbInternal_hks_fileExist {
extern char string_8;

void* hkbInternal_lua_getallocf(void* context, void** outValue);
void* hkbInternal_hksf_fopen(void* owner, void* registry, void* value, void* local);
void hkbInternal_hksf_fclose(void* object, bool flag);

int hkbInternal_hks_fileExist(void* context, void* owner)
{
    void* local;
    void* value = hkbInternal_lua_getallocf(context, &local);
    void* object = hkbInternal_hksf_fopen(owner, &string_8, value, local);
    if (object != 0) {
        hkbInternal_hksf_fclose(object, true);
        return 1;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_fileExist

// @f4 0x141a3db00
namespace ns_hkbInternal_hks_preloader {
namespace hkbInternal {
struct HksObject {
  int t;
  union {
    void *pointer;
    double number;
    unsigned __int64 bits;
  } v;
};
struct lua_State {
  char stateHeader[72];
  HksObject *top, *base;
  char stackBounds[24];
  HksObject globals;
};
const char *luaL_checklstring(lua_State *, int, unsigned __int64 *);
void hksi_lua_pushlstring(lua_State *, const char *, unsigned __int64);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
void luaL_argcheck(lua_State *, int, int, const char *);
inline void getField(lua_State *s, HksObject table, const char *key) {
  if (!key) {
    HksObject *out = s->top;
    out->t = 0;
    s->top = out + 1;
  } else
    hksi_lua_pushlstring(s, key, strlen(key));
  HksObject value = hks_obj_getfield(s, table, s->top[-1]);
  HksObject *out = s->top;
  s->top = out - 1;
  out--;
  *out++ = value;
  s->top = out;
}
inline int type(lua_State *s) {
  return s->top - 1 >= s->base ? (s->top[-1].t & 15) : -1;
}
inline void removeSecond(lua_State *s) {
  HksObject *top = s->top;
  HksObject *item = top - 2;
  for (int i = 0; i < 2; ++i, ++item)
    *item = item[1];
  s->top = top - 1;
}
namespace hks {
// src: PC_PDB_2019 0x141a3db00
int preloader(lua_State *s) {
  const char *name = luaL_checklstring(s, 1, 0);
  getField(s, s->globals, "package");
  int t = type(s);
  if (t != 5 && t != 12)
    luaL_error(s, "global 'package' should be a table");
  getField(s, s->top[-1], "preload");
  t = type(s);
  if (t != 5 && t != 12)
    luaL_error(s, "'package.preload' must be a table");
  getField(s, s->top[-1], name);
  if (s->top - 1 >= s->base && !(s->top[-1].t & 15)) {
    s->top -= 3;
    return 0;
  }
  removeSecond(s);
  removeSecond(s);
  int callable = false;
  HksObject *function = s->top - 1;
  if (function >= s->base) {
    unsigned kind = function->t & 15u;
    callable = (kind - 9 <= 1);
  }
  luaL_argcheck(s, callable, 1, "preloader expects a function");
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_preloader

// @f4 0x141a3dd80
namespace ns_hkbInternal_hks_getNextFile {
// src: PC_PDB_2019 0x141a3dd80
namespace hkbInternal {
namespace hks {

size_t getNextFile(const char* sPath, char* buff, const char* name, size_t index)
{
    size_t nameLen = strlen(name);
    size_t pathLen = strlen(sPath);
    if (index >= pathLen)
    {
        return (size_t)-1;
    }

    const char* start = sPath + index;
    while (*start == ';' || *start == ' ' || *start == '\t' || *start == '\n' || *start == '\r')
    {
        ++start;
    }

    const char* p = start;
    while (*p != '\0' && *p != '?')
    {
        if (*p == ';')
        {
            size_t len = p - start;
            memcpy(buff, start, len);
            buff[len] = '\0';
            return p - sPath;
        }
        ++p;
    }

    size_t len = p - start;
    memcpy(buff, start, len);
    buff += len;
    memcpy(buff, name, nameLen);
    buff += nameLen;
    *buff = '\0';

    if (*p != '\0')
    {
        ++p;
        start = p;
        while (*p != '\0' && *p != ';')
        {
            ++p;
        }
        size_t tailLen = p - start;
        memcpy(buff, start, tailLen);
        buff[tailLen] = '\0';
    }

    return p - sPath;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_getNextFile

// @f4 0x141a3deb0
namespace ns_hkbInternal_hks_load_dll {
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(const char* lpLibFileName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* lpProcName);

namespace hkbInternal {
struct lua_State;
void hks_pushcclosure(lua_State* L, int (*fn)(lua_State*), int n, const char* name, int a, int b);

namespace hks {
// src: PC_PDB_2019 0x141a3deb0
int load_dll(lua_State* s, const char* filename, const char* func_name);
}
}

int hkbInternal::hks::load_dll(lua_State* s, const char* filename, const char* func_name)
{
    void* dll = LoadLibraryA(filename);
    if (dll)
    {
        void* func = GetProcAddress(dll, func_name);
        if (func)
        {
            hks_pushcclosure(s, (int (*)(lua_State*))func, 0, func_name, 0, 0);
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_load_dll

// @f4 0x141a3df20
namespace ns_hkbInternal_hks_vm_loader {
// src: PC_PDB_2019 0x141a3df20
// hkbInternal::hks::vm_loader (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): the package loader that looks
// the module name up along package.path and loads the first file found.

namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    // src: PC_PDB_2019 (hks::ApiStack)
    struct ApiStack
    {
        HksObject* top;         // 00
        HksObject* base;        // 08
        HksObject* alloc_top;   // 10
        HksObject* bottom;      // 18
    };

    // src: PC_PDB_2019 (lua_State, reduced)
    struct lua_State
    {
        void* m_header[2];      // 00 (ChunkHeader)
        void* m_global;         // 10
        void* m_callStack[6];   // 18 (hks::CallStack)
        ApiStack m_apistack;    // 48
    };

    const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
    int luaL_loadfile(lua_State* s, const char* filename);   // hksi_luaL_loadstring (static in its unit)
    void replace_with_slash(char* str, char from, char to);

namespace hks
{
    extern const char string_1837[];   // "path"

    // Static helpers of this unit (hks::getPathString, hks::fileExist, hks::getNextFile).
    const char* hkbInternal_hks_getPathString(lua_State* s, const char* fieldName);
    int hkbInternal_hks_fileExist(lua_State* s, const char* filename);
    __int64 getNextFile(const char* path, char* filename, const char* name, __int64 pos);

    // src: PC_PDB_2019 0x141a3df20
    int vm_loader(lua_State* s)
    {
        char pname[256];
        char filename[256];
        const char* name = luaL_checklstring(s, 1, 0);
        const char* path = hkbInternal_hks_getPathString(s, string_1837);
        memcpy(pname, name, strlen(name) + 1);
        replace_with_slash(pname, '.', '\\');
        for (__int64 pos = getNextFile(path, filename, pname, 0); pos != -1; pos = getNextFile(path, filename, pname, pos))
        {
            if (hkbInternal_hks_fileExist(s, filename))
            {
                if (luaL_loadfile(s, filename))
                {
                    --s->m_apistack.top;
                    return 0;
                }
                return 1;
            }
        }
        return 0;
    }
}
}
}   // namespace ns_hkbInternal_hks_vm_loader

// @f4 0x141a49330
namespace ns_hkbInternal_hks_GettableProfiler_NodeC_ctor {
uint64_t * hkbInternal_hks_GettableProfiler_NodeC_ctor(uint64_t *argument1)
{
  int64_t value1;
  uint64_t *value2;

  value2 = argument1;
  for (value1 = 0xe; value1 != 0; value1 = value1 + -1) {
    *value2 = 0;
    value2 = value2 + 1;
  }
  return argument1;
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_NodeC_ctor

// @f4 0x141a49350
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*, Object2*);
};

extern unsigned char hkbInternal_hks_Preprocessor_PreprocessorStateProxy_vftable[];

Object* hkbInternal_hks_Preprocessor_PreprocessorStateProxy_ctor(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m0 = hkbInternal_hks_Preprocessor_PreprocessorStateProxy_vftable;
    apArg1->m10 = apArg3->vf8(apArg2, apArg3);
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_ctor

// @f4 0x141a494e0
namespace ns_hkbInternal_hks_StringReader_ctor {
namespace hkbInternal {

struct lua_State;

const char* luaL_checklstring(lua_State* L, int narg, unsigned __int64* len);

namespace hks {

enum AllocTypes { HKS_MEMCAT_STRING_READER = 22 };   // type name from the callee symbol; enumerator named here, value from the call

void* getMemoryNoHeader(lua_State* L, unsigned __int64 size, AllocTypes type);

// Reads a chunk from a Lua string on top of the stack.  src: PC_PDB_2019
class StringReader {
public:
    StringReader(lua_State* L);

    char* m_data;
    unsigned __int64 m_dataSize;
    unsigned __int64 m_size;
    lua_State* m_state;
};

// src: PC_PDB_2019 0x141a494e0
StringReader::StringReader(lua_State* L)
{
    m_state = L;
    const char* str = luaL_checklstring(L, -1, &m_dataSize);
    m_size = m_dataSize;
    m_data = static_cast<char*>(getMemoryNoHeader(m_state, m_size, HKS_MEMCAT_STRING_READER));
    memcpy(m_data, str, m_size);
}

}   // namespace hks
}   // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StringReader_ctor

// @f4 0x141a49880
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal {
// src: PC_PDB_2019 0x141a49880

extern "C" void hkbInternal_hks_MemoryManager_release(void* self, void* ptr, unsigned long long size, uint32_t allocType);

struct LocalInfo {
    uint8_t unk00[0x10];
};

struct Chunk {
    uint8_t unk00[0x100];
    LocalInfo* data;
    Chunk* next;
    uint8_t unk110[0x8];
};

struct HksContext {
    uint8_t unk00[0x10];
    void* memoryManager;
};

struct HksDynamicDestructVector_141a49880 {
    HksContext* context;
    uint8_t unk08[0x118];
    Chunk* firstChunk;
    uint8_t unk128[0x8];
    uint64_t count;
    LocalInfo* endPtr;
    uint8_t unk140[0x8];
};

extern "C" void hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal(HksDynamicDestructVector_141a49880* self)
{
    if (self->count != 0) {
        Chunk* chunk = self->firstChunk;
        LocalInfo* cur = chunk->data;
        if (cur != nullptr) {
            do {
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (cur == chunk->data + 15) {
                    chunk = chunk->next;
                    if (chunk != nullptr) {
                        cur = chunk->data;
                    } else {
                        cur = nullptr;
                        chunk = nullptr;
                    }
                } else {
                    ++cur;
                }
            } while (cur != self->endPtr && cur != nullptr);
        }
    }

    Chunk* node = self->firstChunk->next;
    if (node != nullptr) {
        do {
            void* mm = self->context->memoryManager;
            Chunk* next = node->next;
            hkbInternal_hks_MemoryManager_release(mm, node, 0x118, 0x21);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal

// @f4 0x141a49950
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_2 {
void hkbInternal_hks_MemoryManager_release(__int64, __int64, int, int);

void hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_2(__int64 obj)
{
    __int64 ptr;
    __int64 cursor;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 ptr6;
    __int64 ptr7;
    if (*(__int64*)((char*)obj + 0x1990) != 0) {
        ptr = *(__int64*)((char*)obj + 0x1980);
        cursor = *(__int64*)((char*)ptr + 0x1960);
        if (cursor != 0) {
            again:
            ptr2 = *(__int64*)((char*)*(__int64*)((char*)cursor + 0x620) + 0x608);
            if (ptr2 != 0) {
                do {
                    ptr3 = *(__int64*)cursor;
                    ptr4 = *(__int64*)((char*)ptr2 + 0x608);
                    hkbInternal_hks_MemoryManager_release(*(__int64*)((char*)ptr3 + 0x10), ptr2, 1560, 33);
                    ptr2 = ptr4;
                } while (ptr4 != 0);
            }
            if (cursor == *(__int64*)((char*)ptr + 0x1960) + 4872) {
                ptr = *(__int64*)((char*)ptr + 0x1968);
                if (ptr != 0) {
                    cursor = *(__int64*)((char*)ptr + 0x1960);
                    goto done;
                }
                cursor = 0;
                ptr = 0;
                goto done;
            }
            cursor += 1624;
            done:
            if (cursor != *(__int64*)((char*)obj + 0x1998)) {
                if (cursor != 0) goto again;
            }
        }
    }
    ptr5 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x1980) + 0x1968);
    if (ptr5 != 0) {
        do {
            ptr6 = *(__int64*)obj;
            ptr7 = *(__int64*)((char*)ptr5 + 0x1968);
            hkbInternal_hks_MemoryManager_release(*(__int64*)((char*)ptr6 + 0x10), ptr5, 6520, 33);
            ptr5 = ptr7;
        } while (ptr7 != 0);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_2

// @f4 0x141a49a80
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_3 {
// src: PC_PDB_2019 0x141a49880
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void hkbInternal_hks_MemoryManager_release(void* self, void* ptr, unsigned long long size, uint32_t allocType);

struct LocalInfo {
    uint8_t unk00[0x10];
};

struct Chunk {
    uint8_t unk00[0x100];
    LocalInfo* data;
    Chunk* next;
    uint8_t unk110[0x8];
};

struct HksContext {
    uint8_t unk00[0x10];
    void* memoryManager;
};

struct HksDynamicDestructVector_141a49880 {
    HksContext* context;
    uint8_t unk08[0x118];
    Chunk* firstChunk;
    uint8_t unk128[0x8];
    uint64_t count;
    LocalInfo* endPtr;
    uint8_t unk140[0x8];
};

// hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockState,16,2>::~HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockSt in the 2019 PC symbols; placeholder name kept (template: hkbInternal::hks::HksDynamicDestructVector<hkbInternal::hks::CodeGenerator::BlockState,16,2>::~HksDynamicDestr)
extern "C" void hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_3(HksDynamicDestructVector_141a49880* self)
{
    if (self->count != 0) {
        Chunk* chunk = self->firstChunk;
        LocalInfo* cur = chunk->data;
        if (cur != nullptr) {
            do {
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (cur == chunk->data + 15) {
                    chunk = chunk->next;
                    if (chunk != nullptr) {
                        cur = chunk->data;
                    } else {
                        cur = nullptr;
                        chunk = nullptr;
                    }
                } else {
                    ++cur;
                }
            } while (cur != self->endPtr && cur != nullptr);
        }
    }

    Chunk* node = self->firstChunk->next;
    if (node != nullptr) {
        do {
            void* mm = self->context->memoryManager;
            Chunk* next = node->next;
            hkbInternal_hks_MemoryManager_release(mm, node, 0x118, 0x21);
            node = next;
        } while (node != nullptr);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_3

// @f4 0x141a49b50
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_4 {
struct Manager {
    uint8_t pad0[0x10];
    void* m10;
};

struct Node {
    uint8_t pad0[0x440];
    void* m440;
    void* m448;
};

struct Outer {
    Manager* m0;
    uint8_t pad8[0x458];
    Node* m460;
    uint8_t pad468[0x8];
    void* m470;
    void* m478;
};

void hkbInternal_hks_MemoryManager_release(void*, void*, int, int);

void hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_4(Outer* p)
{
    if (p->m470 != 0) {
        Node* n = p->m460;
        void* x = n->m440;
        if (x != 0) {
            do {
                if (x == (uint8_t*)n->m440 + 0x330) {
                    n = (Node*)n->m448;
                    if (n != 0) {
                        x = n->m440;
                    } else {
                        x = 0;
                        n = 0;
                    }
                } else {
                    x = (uint8_t*)x + 0x110;
                }
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (x == p->m478) break;
            } while (x != 0);
        }
    }
    Node* q = (Node*)((Node*)p->m460)->m448;
    while (q != 0) {
        Manager* mgr = p->m0;
        void* next = q->m448;
        hkbInternal_hks_MemoryManager_release(mgr->m10, q, 0x458, 0x21);
        q = (Node*)next;
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_4

// @f4 0x141a49c20
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_5 {
namespace hkbInternal
{

namespace hks
{

enum AllocTypes // src: PC_PDB_2019 0x141a064d0
{
    AllocType_VectorBlock = 0x21 // src: reasoned from the allocation released here
};

class MemoryManager
{
public:
    void release(void* allocation, size_t size, AllocTypes type) throw(); // src: PC_PDB_2019 0x141a064d0
};

} // namespace hks

struct lua_State // src: PC_PDB_2019
{
    std::aligned_storage<16, 8>::type gcHeader; // src: reasoned from the state object header
    hks::MemoryManager* memoryManager; // src: reasoned from the block release call
};

namespace hks
{

class CodeGenerator
{
public:
    class ExpDescription // src: PC_PDB_2019 0x141a49c20
    {
        std::aligned_storage<112, 8>::type expression; // src: reasoned from the element stride
    };
};

template <class T, int BlockSize, int Growth>
class HksDynamicVector // src: PC_PDB_2019 0x141a4a550
{
protected:
    struct Block
    {
        typename std::aligned_storage<sizeof(T) * BlockSize, __alignof(T)>::type storage;
        T* data;
        Block* next;
        Block* previous;
    }; // src: reasoned from block traversal and allocation size

    // src: reasoned from the inline block and the active element range
    lua_State* state;
    Block inlineBlock;
    Block* head;
    Block* tail;
    size_t count;
    T* endItem;
    Block* endBlock;
};

template <class T, int BlockSize, int Growth>
class HksDynamicDestructVector : public HksDynamicVector<T, BlockSize, Growth>
{
public:
    ~HksDynamicDestructVector();
};

// src: PC_PDB_2019 0x141a49c20
template <>
HksDynamicDestructVector<CodeGenerator::ExpDescription, 4, 2>::~HksDynamicDestructVector()
{
    if (count)
    {
        CodeGenerator::ExpDescription* item = head->data;
        Block* current = head;
        while (item)
        {
            item->~ExpDescription();
            if (item == current->data + 3)
            {
                current = current->next;
                if (current)
                {
                    item = current->data;
                }
                else
                {
                    item = 0;
                    current = 0;
                }

                if (item == endItem)
                    break;
            }
            else if (++item == endItem)
            {
                break;
            }
        }
    }

    Block* block = head->next;
    while (block)
    {
        Block* next = block->next;
        state->memoryManager->release(block, sizeof(Block), AllocType_VectorBlock);
        block = next;
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_5

// @f4 0x141a49cf0
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_6 {
namespace hkbInternal {
namespace hks {

// Chunk types of the script heap.
enum AllocTypes : __int32
{
    Alloc_Dynamic_Buffer = 0x21
};

// hkbInternal::hks::MemoryManager::release
void hkbInternal_hks_MemoryManager_release(void* memory, void* block, unsigned __int64 size, AllocTypes type);

struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct HksGlobal
{
    void* m_memory;
};

struct lua_State : ChunkHeader
{
    HksGlobal* m_global;
};

class CodeGenerator
{
public:
    // One row of the expression table; 0x70 bytes wide.
    class ExpDescription
    {
    public:
        unsigned __int64 m_storage[14];
    };
};

template <class T, int N, int M>
class HksDynamicVector
{
public:
    struct Node
    {
        unsigned __int64 m_bufferStorage[N * sizeof(T) / 8];
        T* m_buffer;
        Node* m_nextNode;
        Node* m_prevNode;
    };

    lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

template <class T, int N, int M>
class HksDynamicDestructVector : public HksDynamicVector<T, N, M>
{
public:
    ~HksDynamicDestructVector();
};

// src: PC_PDB_2019 0x141a49cf0
template <>
HksDynamicDestructVector<CodeGenerator::ExpDescription, 8, 2>::~HksDynamicDestructVector()
{
    typedef CodeGenerator::ExpDescription ExpDescription;

    if (this->m_bufferCurrentPlace != 0)
    {
        HksDynamicVector<ExpDescription, 8, 2>::Node* node = this->m_firstNode;
        ExpDescription* buffer = node->m_buffer;
        if (buffer != 0)
        {
            do
            {
                // Q14: keeps the end pointer read inside the loop, as the original does
                std::atomic_signal_fence(std::memory_order_seq_cst);
                if (buffer == node->m_buffer + 7)
                {
                    node = node->m_nextNode;
                    if (node != 0)
                    {
                        buffer = node->m_buffer;
                    }
                    else
                    {
                        buffer = 0;
                        node = 0;
                    }
                }
                else
                {
                    ++buffer;
                }
            }
            while (buffer != this->m_bufferNextPlace && buffer != 0);
        }
    }

    HksDynamicVector<ExpDescription, 8, 2>::Node* nextNode = this->m_firstNode->m_nextNode;
    while (nextNode != 0)
    {
        HksDynamicVector<ExpDescription, 8, 2>::Node* followingNode = nextNode->m_nextNode;
        hkbInternal_hks_MemoryManager_release(&this->m_state->m_global->m_memory, nextNode, sizeof(*nextNode), Alloc_Dynamic_Buffer);
        nextNode = followingNode;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_6

// @f4 0x141a49dc0
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_7 {
void hkbInternal_hks_MemoryManager_release(__int64, __int64, int, int);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(__int64);

void hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_7(__int64 obj)
{
    __int64 ptr;
    __int64 index;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    if (*(__int64*)((char*)obj + 0x590) != 0) {
        ptr = *(__int64*)((char*)obj + 0x580);
        index = *(__int64*)((char*)ptr + 0x560);
        if (index != 0) {
            again:
            hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(index);
            if (index == *(__int64*)((char*)ptr + 0x560) + 1032) {
                ptr = *(__int64*)((char*)ptr + 0x568);
                if (ptr != 0) {
                    index = *(__int64*)((char*)ptr + 0x560);
                    goto done;
                }
                index = 0;
                ptr = 0;
                goto done;
            }
            index += 344;
            done:
            if (index != *(__int64*)((char*)obj + 0x598)) {
                if (index != 0) goto again;
            }
        }
    }
    ptr2 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x580) + 0x568);
    if (ptr2 != 0) {
        do {
            ptr3 = *(__int64*)obj;
            ptr4 = *(__int64*)((char*)ptr2 + 0x568);
            hkbInternal_hks_MemoryManager_release(*(__int64*)((char*)ptr3 + 0x10), ptr2, 1400, 33);
            ptr2 = ptr4;
        } while (ptr4 != 0);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_7

// @f4 0x141a49ea0
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_8 {
struct Node_141a4a1a0;

struct Node_141a49ea0 {
    uint8_t unk00[0x7840];
    Node_141a49ea0* unk7840;
    Node_141a49ea0* unk7848;
};

struct Owner {
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root {
    Owner* unk00;
    uint8_t unk08[0x7858];
    Node_141a49ea0* unk7860;
    uint8_t unk7868[0x8];
    Node_141a49ea0* unk7870;
    Node_141a49ea0* unk7878;
};

void hkbInternal_hks_CodeGenerator_FunctionGenerationState_dtor(Node_141a49ea0* node);
void hkbInternal_hks_MemoryManager_release(void*,Node_141a4a1a0*,uint32_t,uint32_t);

void hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_8(Root* root)
{
    if (root->unk7870) {
        Node_141a49ea0* container = root->unk7860;
        Node_141a49ea0* node = container->unk7840;
        while (node) {
            hkbInternal_hks_CodeGenerator_FunctionGenerationState_dtor(node);
            Node_141a49ea0* current = container->unk7840;
            if (node == (Node_141a49ea0*)((uint8_t*)current + 0x5a30)) {
                container = container->unk7848;
                if (container)
                    node = container->unk7840;
                else {
                    node = 0;
                    container = 0;
                }
            } else {
                node = (Node_141a49ea0*)((uint8_t*)node + 0x1e10);
            }
            if (node == root->unk7878)
                break;
            if (!node)
                break;
        }
    }

    Node_141a49ea0* node = root->unk7860->unk7848;
    while (node) {
        Node_141a49ea0* next = node->unk7848;
        hkbInternal_hks_MemoryManager_release(root->unk00->unk10, (Node_141a4a1a0*)node, 0x7858, 0x21);
        node = next;
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_8

// @f4 0x141a49f80
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_9 {

namespace hkbInternal { namespace hks {
enum AllocTypes { AllocType_21 = 0x21 };
class MemoryManager { public: void release(void*, unsigned __int64, AllocTypes); };
struct LoopState { unsigned char pad0[0x18]; };
struct Block { unsigned char pad0[0x60]; LoopState* data; Block* next; unsigned char pad70[8]; };
struct Owner { unsigned char pad0[0x10]; MemoryManager* manager; };
struct Vector { Owner* owner; unsigned char pad8[0x78]; Block* blocks; unsigned char pad88[8]; unsigned __int64 size; LoopState* end; };
}}

// src: PC_PDB_2019 0x141a49f80
void hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_9(hkbInternal::hks::Vector* self)
{
    if (self->size != 0) {
        hkbInternal::hks::LoopState* current = self->blocks->data;
        hkbInternal::hks::Block* block = self->blocks;
        do {
            if (current == 0)
                break;
            if (current == block->data + 3) {
                block = block->next;
                if (block != 0) {
                    current = block->data;
                } else {
                    current = 0;
                    block = 0;
                }
            } else {
                current = current + 1;
            }
        } while (current != self->end && current != 0);
    }
    hkbInternal::hks::Block* blockToFree = self->blocks->next;
    if (blockToFree != 0) {
        do {
            hkbInternal::hks::Block* next = blockToFree->next;
            self->owner->manager->release(blockToFree, sizeof(hkbInternal::hks::Block), hkbInternal::hks::AllocType_21);
            blockToFree = next;
        } while (blockToFree != 0);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_9

// @f4 0x141a51000
namespace ns_hkbInternal_hks_obj_isstring {
int hkbInternal_hks_obj_isstring(const uint32_t* object)
{
    uint32_t value = *object & 0xf;
    return value - 3 <= 1;
}
}   // namespace ns_hkbInternal_hks_obj_isstring

// @f4 0x141a51020
namespace ns_hkbInternal_hks_obj_isstruct {
struct Object
{
    uint8_t unknown000;
};

int hkbInternal_hks_obj_isstruct(Object* object)
{
    return (object->unknown000 & 0xf) == 0xc;
}
}   // namespace ns_hkbInternal_hks_obj_isstruct

// @f4 0x141a51030
namespace ns_hkbInternal_hks_obj_istable {
struct Object;

struct Object
{
    int m0; // +0x0
};


int hkbInternal_hks_obj_istable(Object* apArg1)
{
    if ((apArg1->m0 & 0xf) != 5)
    {
        if ((apArg1->m0 & 0xf) != 0xc)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_obj_istable

// @f4 0x141a51050
namespace ns_hkbInternal_hks_obj_isthread {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    struct HksObject
    {
        uint8_t unknown000;
    };
}

int hkbInternal_hks_obj_isthread(const hkbInternal::HksObject* x)
{
    return (x->unknown000 & 0xf) == 8;
}
}   // namespace ns_hkbInternal_hks_obj_isthread

// @f4 0x141a51060
namespace ns_hkbInternal_hks_obj_isuserdata {
struct Object;

struct Object
{
    int m0; // +0x0
};


int hkbInternal_hks_obj_isuserdata(Object* apArg1)
{
    if ((apArg1->m0 & 0xf) != 7)
    {
        if ((apArg1->m0 & 0xf) != 2)
        {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_obj_isuserdata

// @f4 0x141a51080
namespace ns_hkbInternal_hks_obj_newboolean {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
};


bool hkbInternal_hks_obj_newboolean(int apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    apArg2->m8 = (apArg1 != 0);
    return (apArg1 != 0);
}
}   // namespace ns_hkbInternal_hks_obj_newboolean

// @f4 0x141a510a0
namespace ns_hkbInternal_hks_obj_newinteger {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct HksObject
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    float value;
};

void hks_obj_newinteger(int number, HksObject* object);

}

void hkbInternal::hks_obj_newinteger(int number, HksObject* object)
{
    object->unknown000 = 3;
    object->value = static_cast<float>(number);
}
}   // namespace ns_hkbInternal_hks_obj_newinteger

// @f4 0x141a510c0
namespace ns_hkbInternal_hks_obj_newlightuserdata {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};


void hkbInternal_hks_obj_newlightuserdata(void* apArg1, Object* apArg2)
{
    apArg2->m8 = apArg1;
    apArg2->m0 = 2;
}
}   // namespace ns_hkbInternal_hks_obj_newlightuserdata

// @f4 0x141a510d0
namespace ns_hkbInternal_hks_obj_newnil {
namespace hkbInternal {

// A script value: an 8-byte tagged slot in the object representation.
struct HksValue {
    void* m_data;
};

// A script object value: a type tag followed by its value.
struct HksObject {
    unsigned int t;
    HksValue v;
};

void hks_obj_newnil(HksObject* ret);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a510d0
// Initialize a script object to the nil value by clearing its type tag.
void hkbInternal::hks_obj_newnil(hkbInternal::HksObject* ret)
{
    ret->t = 0u;
}
}   // namespace ns_hkbInternal_hks_obj_newnil

// @f4 0x141a510e0
namespace ns_hkbInternal_hks_obj_newnumber {
namespace hkbInternal
{
// Tag of the value an object slot holds.
enum HksType
{
    HKS_OBJ_TYPE_NUMBER = 3
};

// The payload of one script value.
union HksValue
{
    void* p;
    double d;
    float n;
};

struct HksObject
{
    unsigned int t;   // 0x00
    HksValue v;       // 0x08
};

void hks_obj_newnumber(float n, HksObject* ret);
}

// src: PC_PDB_2019 0x141a510e0
void hkbInternal::hks_obj_newnumber(float n, hkbInternal::HksObject* ret)
{
    ret->v.n = n;
    ret->t = hkbInternal::HKS_OBJ_TYPE_NUMBER;
}
}   // namespace ns_hkbInternal_hks_obj_newnumber

// @f4 0x141a510f0
namespace ns_hkbInternal_hks_obj_pop {
// Havok Script interpreter types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141a510f0

namespace hkbInternal
{
union HksValue
{
    void* m_pointer;
    double m_number;
    unsigned long long m_raw;
};

struct HksObject
{
    unsigned int t; // 0x00
    HksValue v;     // 0x08
};

namespace hks
{
struct ChunkHeader
{
    unsigned int m_type; // 0x00
    unsigned int m_flags; // 0x04
    void* m_chunk;       // 0x08
};

class HksGlobal;

struct CallStack
{
    char m_data[48]; // 0x00
};

struct ApiStack
{
    HksObject* m_top; // 0x00
};
}

struct lua_State
{
    hks::ChunkHeader m_header;   // 0x00
    hks::HksGlobal* m_global;    // 0x10
    hks::CallStack m_callStack;  // 0x18
    hks::ApiStack m_apistack;    // 0x48
};

void hks_obj_pop(lua_State* s, HksObject* ret)
{
    HksObject* top = s->m_apistack.m_top;
    HksObject value = top[-1];
    s->m_apistack.m_top = top - 1;
    *ret = value;
}
}
}   // namespace ns_hkbInternal_hks_obj_pop

// @f4 0x141a51110
namespace ns_hkbInternal_hks_obj_push {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};


void* hkbInternal_hks_obj_push(Object* apArg1, Object2* apArg2)
{
    Object3* value = apArg1->m48;
    apArg1->m48->m0 = apArg2->m0;
    value->m8 = apArg2->m8;
    apArg1->m48 = (Object3*)&value->m10;
    return &value->m10;
}
}   // namespace ns_hkbInternal_hks_obj_push

// @f4 0x141a51130
namespace ns_hkbInternal_hks_obj_toboolean {
// addr: 0x141a51130
// src: reasoned from tagged layout

union HksValue {
    void* ptr;
    float number;
    unsigned int native;
    int boolean;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

int hkbInternal_hks_obj_toboolean(const HksObject* obj)
{
    unsigned int type = obj->t & 0xF;
    return type != 0 && (type != 1 || obj->v.native != 0);
}
}   // namespace ns_hkbInternal_hks_obj_toboolean

// @f4 0x141a51150
namespace ns_hkbInternal_hks_obj_tointeger {
// src: PC_PDB_2019 0x141a51150

namespace hkbInternal
{
struct lua_State;
struct HksObject;

float hks_obj_tonumber(lua_State* s, const HksObject* obj);

int hks_obj_tointeger(lua_State* s, const HksObject* obj)
{
    return (int)hks_obj_tonumber(s, obj);
}
}
}   // namespace ns_hkbInternal_hks_obj_tointeger

// @f4 0x141a51170
namespace ns_hkbInternal_hks_obj_topointer {
struct State {
    uint32_t flags;
    uint32_t unk04;
    void* object;
};

void* hkbInternal_hks_obj_topointer(State* state)
{
    int kind = (int)(state->flags & 0xF);
    switch (kind)
    {
    case 2:
    case 7:
        if (kind == 7)
            return (uint8_t*)state->object + 0x20;
        if (kind != 2)
            break;
        return state->object;
    case 5:
    case 8:
    case 9:
    case 10:
    case 12:
        return state->object;
    default:
        break;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_obj_topointer

// @f4 0x141a511e0
namespace ns_hkbInternal_hks_obj_tothread {
// Returns the pointer payload when the low four type bits of the header equal 8, else null. Name unknown.
struct hkbInternal_hks_obj_tothread_Value
{
    unsigned int uiFlags;  // 00
    void* pPayload;        // 08
};

void* hkbInternal_hks_obj_tothread(const hkbInternal_hks_obj_tothread_Value* apValue)
{
    if ((apValue->uiFlags & 0xF) == 8)
    {
        return apValue->pPayload;
    }
    return nullptr;
}
}   // namespace ns_hkbInternal_hks_obj_tothread

// @f4 0x141a511f0
namespace ns_hkbInternal_hks_obj_touserdata {
// For type 7 returns the block inside the payload at offset 0x20, for type 2 the payload itself, else null. Name unknown.
struct hkbInternal_hks_obj_touserdata_Payload
{
    char cHeader[0x20];  // 00
    char cData[1];       // 20
};

struct hkbInternal_hks_obj_touserdata_Value
{
    unsigned int uiFlags;              // 00
    hkbInternal_hks_obj_touserdata_Payload* pPayload;   // 08
};

void* hkbInternal_hks_obj_touserdata(const hkbInternal_hks_obj_touserdata_Value* apValue)
{
    unsigned int uiType = apValue->uiFlags & 0xF;
    if (uiType == 7)
    {
        return apValue->pPayload->cData;
    }
    if (uiType == 2)
    {
        return apValue->pPayload;
    }
    return nullptr;
}
}   // namespace ns_hkbInternal_hks_obj_touserdata

// @f4 0x141a51210
namespace ns_hkbInternal_hks_obj_type {
// Returns the type held in the low four bits of the header, reporting types 9 and 10 as type 6. Name unknown.
struct hkbInternal_hks_obj_type_Value
{
    unsigned int uiFlags;  // 00
};

unsigned int hkbInternal_hks_obj_type(const hkbInternal_hks_obj_type_Value* apValue)
{
    unsigned int uiType = apValue->uiFlags & 0xF;
    if (uiType == 9 || uiType == 10)
    {
        return 6;
    }
    return uiType;
}
}   // namespace ns_hkbInternal_hks_obj_type

// @f4 0x141a51230
namespace ns_hkbInternal_hksi_hks_isstruct {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

// Returns non-zero if the Lua stack value at index has the Havok struct type tag.
// src: PC_PDB_2019 0x141a51230
int hksi_hks_isstruct(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 12;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_hks_isstruct

// @f4 0x141a51320
namespace ns_hkbInternal_hksi_hks_obj_push {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x48];
    Object3* m48; // +0x48
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};


void* hkbInternal_hksi_hks_obj_push(Object* apArg1, Object2* apArg2)
{
    Object3* value = apArg1->m48;
    apArg1->m48->m0 = apArg2->m0;
    value->m8 = apArg2->m8;
    apArg1->m48 = (Object3*)&value->m10;
    return &value->m10;
}
}   // namespace ns_hkbInternal_hksi_hks_obj_push

// @f4 0x141a51340
namespace ns_hkbInternal_hksi_lua_checkstack {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* state, int count);
        };
    }

    struct StackValue
    {
        uint8_t data[16];
    };

    struct lua_State
    {
        uint8_t unknown000[0x18];
        hks::CallStack callStack;
        uint8_t unknown019[0x2F];
        StackValue* unknown048;
        uint8_t unknown050[8];
        StackValue* unknown058;
    };

    int hksi_lua_checkstack(lua_State* state, int count)
    {
        if (count > 0 && state->unknown048 + count > state->unknown058)
            state->callStack.growApiStack(state, count);
        return 1;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_checkstack

// @f4 0x141a51380
namespace ns_hkbInternal_hksi_lua_equal {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    uint64_t v;
};

struct HksClosure {
    uint8_t unk00[0x18];
    uint64_t env;
    uint8_t unk20[0x10];
    HksObject upvalues[1];
};

struct GlobalState {
    uint8_t unk00[0x1c8];
    HksObject registry;
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
    uint8_t unk18[0x30];
    HksObject* top;
    HksObject* base;
    uint8_t unk58[0x18];
    HksObject globals;
    HksObject envCache;
};

int hks_obj_equal(lua_State* L, const HksObject* a, const HksObject* b);

}  // namespace hkbInternal

static __forceinline const hkbInternal::HksObject* index2adr(
    hkbInternal::lua_State* L, int idx, int& invalid) {
    if (idx > -10000) {
        if (idx > 0) {
            hkbInternal::HksObject* o = (L->base - 1) + idx;
            if (o < L->top) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        if (idx < 0) {
            hkbInternal::HksObject* o = L->top + idx;
            if (o >= L->base) {
                invalid = 0;
                return o;
            }
            invalid = 1;
            return 0;
        }
        invalid = 1;
        return 0;
    }
    invalid = 0;
    if (idx == -10000) {
        return &L->global->registry;
    }
    if (idx == -10002) {
        return &L->globals;
    }
    if (idx == -10001) {
        hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
        uint64_t env = cl->env;
        L->envCache.t = 5;
        L->envCache.v = env;
        return &L->envCache;
    }
    int upIdx = -10003 - idx;
    hkbInternal::HksClosure* cl = reinterpret_cast<hkbInternal::HksClosure*>(L->base[-1].v);
    return &cl->upvalues[upIdx];
}

// src: PC_PDB_2019 0x141a51380
int hksi_lua_cmp(hkbInternal::lua_State* L, int idx1, int idx2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr(L, idx1, inv1);
    const hkbInternal::HksObject* o2 = index2adr(L, idx2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_equal(L, o1, o2);
}
}   // namespace ns_hkbInternal_hksi_lua_equal

// @f4 0x141a51520
namespace ns_hkbInternal_hksi_lua_getfenv {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct HksGlobal
{
    char pad[0x1c8];
    HksObject registry;     // 0x1c8
};

struct Closure
{
    char pad[0x18];
    void* env;              // 0x18
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
    char callStack[0x48 - 0x18];
    HksObject* top;         // 0x48
    HksObject* base;        // 0x50
    char pad[0x70 - 0x58];
    HksObject globals;      // 0x70
    HksObject m_cEnv;       // 0x80
};

void hks_obj_getfenv(lua_State* s, const HksObject* obj, HksObject* result);

// src: PC_PDB_2019 0x141a51520
void hksi_lua_getfenv(lua_State* s, int index)
{
    HksObject* t;
    if (index > -10000)
    {
        if (index > 0)
        {
            t = s->base + index - 1;
            if (t >= s->top)
                goto pushNil;
        }
        else if (index >= 0)
            goto pushNil;
        else
        {
            t = s->top + index;
            if (t < s->base)
                goto pushNil;
        }
    }
    else if (index == -10000)
        t = &s->m_global->registry;
    else if (index == -10002)
        t = &s->globals;
    else if (index == -10001)
    {
        Closure* c = (Closure*)s->base[-1].v;
        void* env = c->env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        t = &s->m_cEnv;
    }
    else
    {
        int n = -10003 - index;
        t = (HksObject*)s->base[-1].v + n + 3;
    }
    {
        HksObject* top = s->top;
        hks_obj_getfenv(s, t, top);
        s->top = top + 1;
        return;
    }
pushNil:
    HksObject* old = s->top;
    HksObject* top = old + 1;
    old->t = 0;
    s->top = top;
}

}
}   // namespace ns_hkbInternal_hksi_lua_getfenv

// @f4 0x141a51610
namespace ns_hkbInternal_hksi_lua_getfield {
struct Value
{
    uint32_t type;
    uint32_t unk04;
    uint64_t data;
};

struct Owner
{
    uint8_t unk0000[0x18];
    uint64_t value18;
    uint8_t unk0020[0x10];
    Value values[1];
};

struct OwnerRef
{
    Owner* owner;
};

struct Unknown10
{
    uint8_t unk0000[0x1c8];
    Value value1c8;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    Unknown10* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Value* cursor;
    Value* values;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Value value70;
    Value value80;
};

static inline Owner* ownerOf(Value* values)
{
    return ((OwnerRef*)values - 1)->owner;
}

void hkbInternal_hksi_lua_pushlstring(Object* object, const char* text, size_t length);
Value* hkbInternal_hks_obj_getfield(Value* result, Object* object, Value first, Value second);

void hkbInternal_hksi_lua_getfield(Object* object, int index, const char* text)
{
    Value* source;

    if (index > -10000)
    {
        if (index > 0)
            source = &(object->values - 1)[index];
        else
            source = &object->cursor[index];
    }
    else if (index == -10000)
    {
        source = &object->unk10->value1c8;
    }
    else if (index == -10002)
    {
        source = &object->value70;
    }
    else if (index == -10001)
    {
        Owner* owner = ownerOf(object->values);
        object->value80.data = owner->value18;
        source = &object->value80;
        source->type = 5;
    }
    else
    {
        Owner* owner = ownerOf(object->values);
        source = &owner->values[-10003 - index];
    }

    Value value = *source;

    if (!text)
    {
        Value* slot = object->cursor;
        slot->type = 0;
        object->cursor = slot + 1;
    }
    else
    {
        hkbInternal_hksi_lua_pushlstring(object, text, strlen(text));
    }

    Value second = object->cursor[-1];
    Value first = value;
    Value result;
    Value* combined = hkbInternal_hks_obj_getfield(&result, object, first, second);
    Value combinedValue = *combined;
    Value* slot = object->cursor - 1;
    *slot = combinedValue;
    object->cursor = slot + 1;
}
}   // namespace ns_hkbInternal_hksi_lua_getfield

// @f4 0x141a51740
namespace ns_hkbInternal_hksi_lua_getglobal {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_lua_getglobal@hkbInternal@@YAXPEAUlua_State@1@PEBD@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	void hksi_lua_getglobal(hkbInternal::lua_State * s, char const * k);
}
namespace hkbInternal {
	void hksi_lua_pushlstring(hkbInternal::lua_State * s, char const * str, unsigned __int64 l);
}
namespace hkbInternal {
	hkbInternal::HksObject hks_obj_getfield(hkbInternal::lua_State * s, hkbInternal::HksObject table, hkbInternal::HksObject key);
}
// ref: Lua 5.1.5 lapi.c lua_getglobal (MIT), the base of Havok Script
namespace hkbInternal {
void hksi_lua_getglobal(lua_State* s, const char* name)
{
    HksObject g = s->globals;
    if (!name)
    {
        hks::ApiStack& a = s->m_apistack; HksObject* t = a.top; t[0].t = 0; a.top = t + 1;
    }
    else
    {
        hksi_lua_pushlstring(s, name, strlen(name));
    }
    hks::ApiStack& st = s->m_apistack;
    HksObject r = hks_obj_getfield(s, g, st.top[-1]);
    HksObject* top = st.top;
    top[-1] = r;
    st.top = top;
}
}
}   // namespace ns_hkbInternal_hksi_lua_getglobal

// @f4 0x141a517d0
namespace ns_hkbInternal_hksi_lua_getmetatable {
struct HksObject {
    uint64_t a;
    uint64_t b;
};

struct lua_State {
    uint8_t pad0[0x10];
    uint64_t reg;
    uint8_t pad18[0x30];
    HksObject* top;
    uint8_t* stack;
    uint8_t pad58[0x18];
    uint8_t base70;
};

int hkbInternal_hks_obj_getmetatable(lua_State* L, const HksObject* obj, HksObject* out);

int hkbInternal_hksi_lua_getmetatable(lua_State* L, int index)
{
    const HksObject* obj;
    if (index > (int)0xffffd8f0) {
        if (index > 0) {
            obj = (const HksObject*)(L->stack + ((int64_t)index << 4) - 0x10);
            if ((uint8_t*)obj >= (uint8_t*)L->top) {
                goto fail;
            }
            goto common;
        } else if (index < 0) {
            obj = (const HksObject*)((uint8_t*)L->top + ((int64_t)index << 4));
            if ((uint8_t*)obj >= (uint8_t*)L->stack) {
                goto common;
            }
            goto fail;
        } else {
            goto fail;
        }
    } else if (index == (int)0xffffd8f0) {
        obj = (const HksObject*)(*(uint8_t**)((uint8_t*)L + 0x10) + 0x1c8);
    } else if (index == (int)0xffffd8ee) {
        obj = (const HksObject*)&L->base70;
    } else if (index == (int)0xffffd8ef) {
        uint8_t* slot = L->stack;
        uint8_t* up = *(uint8_t**)(slot - 8);
        uint64_t value = *(uint64_t*)(up + 0x18);
        *(uint32_t*)((uint8_t*)L + 0x80) = 5;
        *(uint64_t*)((uint8_t*)L + 0x88) = value;
        obj = (const HksObject*)((uint8_t*)L + 0x80);
    } else {
        int64_t off = (int64_t)(int)((int)0xffffd8ed - index);
        uint8_t* slot = L->stack;
        obj = (const HksObject*)(*(uint8_t**)(slot - 8) + ((off + 3) << 4));
    }
common:
    HksObject* top = L->top;
    if (hkbInternal_hks_obj_getmetatable(L, obj, top)) {
        L->top = top + 1;
        return 1;
    }
    return 0;
fail:
    return 0;
}
}   // namespace ns_hkbInternal_hksi_lua_getmetatable

// @f4 0x141a518c0
namespace ns_hkbInternal_hksi_lua_gettable {
namespace hkbInternal
{
    struct HksObject
    {
        int32_t t;
        int32_t pad;
        void* v;
    };

    struct CClosure
    {
        int64_t unk00;
        int64_t unk08;
        int64_t unk10;
        void* m_env;
        int64_t unk20;
        int64_t unk28;
        HksObject m_upvalues[1];
    };

    namespace hks
    {
        struct HksGlobal
        {
            int64_t pad[57];
            HksObject m_registry;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };
    }

    struct lua_State
    {
        int64_t header00;
        int64_t header08;
        hks::HksGlobal* m_global;
        int64_t callStack[6];
        hks::ApiStack m_apistack;
        void* pending;
        HksObject globals;
        HksObject m_cEnv;
    };

    HksObject hks_obj_gettable(lua_State* s, HksObject table, const HksObject* key);

    // src: PC_PDB_2019 0x141a518c0
    void hksi_lua_gettable(lua_State* s, int index)
    {
        const HksObject* table;
        if (index > -10000)
        {
            if (index > 0)
            {
                table = (s->m_apistack.base - 1) + index;
            }
            else
            {
                table = s->m_apistack.top + index;
            }
        }
        else if (index == -10000)
        {
            table = &s->m_global->m_registry;
        }
        else if (index == -10002)
        {
            table = &s->globals;
        }
        else if (index == -10001)
        {
            CClosure* func = static_cast<CClosure*>(s->m_apistack.base[-1].v);
            void* env = func->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v = env;
            table = &s->m_cEnv;
        }
        else
        {
            CClosure* func = static_cast<CClosure*>(s->m_apistack.base[-1].v);
            table = &func->m_upvalues[-10003 - index];
        }

        HksObject result = hks_obj_gettable(s, *table, s->m_apistack.top - 1);
        s->m_apistack.top[-1] = result;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_gettable

// @f4 0x141a519b0
namespace ns_hkbInternal_hksi_lua_insert {
namespace hkbInternal {
namespace hks {
struct Table;

struct Closure {
    char header[0x18];
    Table* m_environment;
};
}

struct HksObject {
    enum Type {
        TTable = 5
    };

    Type t;
    union {
        hks::Closure* closure;
        hks::Table* table;
    } v;
};

namespace hks {
struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* allocBase;
    HksObject* allocEnd;
};
}

struct lua_State {
    char statePrefix[0x48];
    hks::ApiStack m_apistack;
    char stateObjectsPrefix[0x18];
    HksObject m_cEnv;
};

// src: PC_PDB_2019 0x141a519b0
void hksi_lua_insert(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    int distance;
    if (index > 0)
        distance = static_cast<int>(top - s->m_apistack.base) - index + 1;
    else
        distance = -index;

    HksObject* source = top - 1;
    HksObject value = *source;
    HksObject* dest = source;
    ptrdiff_t count = distance;
    if (count > 1) {
        ptrdiff_t remaining = count - 1;
        do {
            HksObject* from = dest - 1;
            *dest = *from;
            dest = from;
            --remaining;
        } while (remaining != 0);
    }
    *(top - count) = value;
    s->m_apistack.top = top;
}
}
}   // namespace ns_hkbInternal_hksi_lua_insert

// @f4 0x141a51a30
namespace ns_hkbInternal_hksi_lua_isboolean {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 1 (boolean).
// src: PC_PDB_2019 0x141a51a30
int hksi_lua_isboolean(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_isboolean

// @f4 0x141a51b20
namespace ns_hkbInternal_hksi_lua_iscfunction {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 10.
// src: PC_PDB_2019 0x141a51b20
int hksi_lua_iscfunction(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 10;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_iscfunction

// @f4 0x141a51c10
namespace ns_hkbInternal_hksi_lua_isfunction {
struct HksObject {
    uint32_t t;
    uint32_t pad4;
    uint64_t v;
};

struct lua_State {
    uint8_t pad0[0x10];
    uint8_t* reg;
    uint8_t pad18[0x30];
    HksObject* top;
    uint8_t* stack;
    uint8_t pad58[0x18];
    HksObject globals;
    HksObject env;
};

int hkbInternal_hksi_lua_isfunction(lua_State* s, int index)
{
    const HksObject* obj;
    if (index > (int)0xffffd8f0) {
        if (index > 0) {
            obj = (const HksObject*)(s->stack + ((int64_t)index << 4) - 0x10);
            if ((uint8_t*)obj >= (uint8_t*)s->top) {
                goto fail;
            }
        } else if (index < 0) {
            obj = (const HksObject*)((uint8_t*)s->top + ((int64_t)index << 4));
            if ((uint8_t*)obj < (uint8_t*)s->stack) {
                goto fail;
            }
        } else {
        fail:
            return 0;
        }
    } else if (index == (int)0xffffd8f0) {
        obj = (const HksObject*)(s->reg + 0x1c8);
    } else if (index == (int)0xffffd8ee) {
        obj = &s->globals;
    } else if (index == (int)0xffffd8ef) {
        uint8_t* slot = s->stack;
        uint8_t* up = *(uint8_t**)(slot - 8);
        uint64_t value = *(uint64_t*)(up + 0x18);
        s->env.t = 5;
        s->env.v = value;
        obj = &s->env;
    } else {
        int64_t off = (int64_t)(int)((int)0xffffd8ed - index);
        uint8_t* slot = s->stack;
        obj = (const HksObject*)(*(uint8_t**)(slot - 8) + ((off + 3) << 4));
    }
    uint32_t t = (obj->t & 0xf) - 9;
    return t <= 1;
}
}   // namespace ns_hkbInternal_hksi_lua_isfunction

// @f4 0x141a51d10
namespace ns_hkbInternal_hksi_lua_isifunction {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* v;
};

struct CClosure {
    uint8_t pad00[0x18];
    void* m_env;
    uint8_t pad20[0x10];
    HksObject m_upvalues[1];
};

struct HksGlobal {
    uint8_t pad00[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    uint8_t pad10[0x10];
};

struct lua_State {
    uint8_t pad00[0x10];
    HksGlobal* m_global;
    uint8_t pad18[0x30];
    ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

// Returns non-zero if the Lua stack value at index has Havok Script type tag 9.
// src: PC_PDB_2019 0x141a51d10
int hksi_lua_isifunction(lua_State* s, int index) {
    HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base + index - 1;
            if (o >= s->m_apistack.top) {
                goto invalid;
            }
        } else if (index < 0) {
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) {
                goto invalid;
            }
        } else {
        invalid:
            return 0;
        }
    } else if (index == -10000) {
        o = &s->m_global->m_registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        void* env = cl->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        o = &s->m_cEnv;
    } else {
        CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v);
        o = &cl->m_upvalues[-10003 - index];
    }
    return (static_cast<uint8_t>(o->t) & 0xF) == 9;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_isifunction
