// Functions of Havok/behavior/script/hkbScriptInternal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <limits.h>
#include <errno.h>
#include <intrin.h>
#include <math.h>
#include <atomic>
#include <stddef.h>
#include <stdint.h>
#include <new>
#include <cstdint>
#include <emmintrin.h>
#include <stdlib.h>

// @f4 0x141a3fb00
namespace ns_hkbInternal_hks_parse_predefined_character_set {
extern uint8_t lambda_1472f570_operator_call_helper;

int hkbInternal_hks_parse_predefined_character_set(uint8_t value)
{
    const uint8_t* table = &lambda_1472f570_operator_call_helper + 0x2df46b8;
    const int16_t* values = (const int16_t*)(&lambda_1472f570_operator_call_helper + 0x2df4a20);

    for (int i = 0; i < 0x14; ++i)
    {
        if (value == table[i])
            return values[i];
    }

    return (int8_t)value;
}
}   // namespace ns_hkbInternal_hks_parse_predefined_character_set

// @f4 0x141a3fb40
namespace ns_hkbInternal_hks_findPrevious {
struct LinkedNode {
    void* unk00;
    void* unk08;
    LinkedNode* next;
};

LinkedNode* hkbInternal_hks_findPrevious(LinkedNode* node, LinkedNode* target)
{
    LinkedNode* current = node;
    for (;;) {
        LinkedNode* next = current->next;
        if (next == target)
            return current;
        current = next;
    }
}
}   // namespace ns_hkbInternal_hks_findPrevious

// @f4 0x141a3fb70
namespace ns_hkbInternal_hks_findRPrevious {
int64_t hkbInternal_hks_findRPrevious(int64_t argument1,int64_t argument2)
{
  for (; (argument1 != 0 && (*(int64_t *)(argument1 + 0x18) != argument2));
      argument1 = *(int64_t *)(argument1 + 0x10)) {
  }
  return argument1;
}
}   // namespace ns_hkbInternal_hks_findRPrevious

// @f4 0x141a3fb90
namespace ns_hkbInternal_hks_check_capture {
uint32_t hkbInternal_hks_check_capture(int *argument1,int argument2)
{
  uint32_t value1;
  uint32_t value2;

  value1 = 0;
  value2 = 0;
  do {
    if (argument1 == (int *)0x0) {
finish:
      return value2 & value1;
    }
    if ((*argument1 == 0x11e) && (argument1[1] == argument2)) {
      value1 = 1;
    }
    if ((*argument1 == 0x11f) && (argument1[1] == argument2)) {
      value2 = 1;
      goto finish;
    }
    argument1 = *(int **)(argument1 + 4);
  } while( true );
}
}   // namespace ns_hkbInternal_hks_check_capture

// @f4 0x141a3fbe0
namespace ns_hkbInternal_hks_patchout_handling {
void hkbInternal_hks_patchout_handling(int64_t *argument1,uint64_t argument2,int64_t argument3,int64_t argument4)
{
  if ((uint64_t *)*argument1 != (uint64_t *)0x0) {
    *(uint64_t *)*argument1 = argument2;
  }
  if ((uint64_t *)argument1[1] != (uint64_t *)0x0) {
    *(uint64_t *)argument1[1] = argument2;
  }
  argument1[1] = argument4;
  *argument1 = argument3;
  return;
}
}   // namespace ns_hkbInternal_hks_patchout_handling

// @f4 0x141a40010
namespace ns_hkbInternal_hks_string_format {
namespace hkbInternal {

// A script value: its type tag in the low four bits, then the value.
struct HksObject {
    uint32_t t;
    union {
        float n;
        void* p;
    } v;
};

enum { LUA_TLIGHTUSERDATA = 2, LUA_TUSERDATA = 7 };

struct lua_State {
    uint8_t stateData[0x48];
    HksObject* top;
    HksObject* base;
};

// A C function's closure: its upvalues follow the header.
struct HksCClosure {
    uint8_t header[0x30];
    HksObject m_upvalues[1];
};

// A full userdata: its payload follows the header.
struct HksUserdata {
    uint8_t header[0x20];
};

enum { LUAL_BUFFERSIZE = 0x200 };

struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[LUAL_BUFFERSIZE];
};

__declspec(noalias) const char* luaL_checklstring(lua_State* s, int narg, size_t* l);
int luaL_checkinteger(lua_State* s, int narg);
float luaL_checknumber(lua_State* s, int narg);
void luaL_argcheck(lua_State* s, int cond, int narg, const char* extramsg);
int luaL_error(lua_State* s, const char* fmt, ...);
void luaL_buffinit(lua_State* s, luaL_Buffer* b);
void luaL_addchar(luaL_Buffer* buffer, char c);
void luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len);
void luaL_addsize(luaL_Buffer* buffer, size_t n);
void luaL_addstring(luaL_Buffer* buffer, const char* s);   // luaL_addstring
void hkbInternal_luaL_addvalue(luaL_Buffer* buffer);                  // luaL_addvalue
char* luaL_prepbuffer(luaL_Buffer* buffer);                 // luaL_prepbuffer
void hkbInternal_luaL_pushresult(luaL_Buffer* buffer);                  // luaL_pushresult
void hksi_lua_pushvalue(lua_State* s, int index);
int hkss_stringPrint(char* destination, size_t destinationSize, const char* format, ...);

extern const char string_5[];   // "\\"
extern const char string_1841[];   // the escaped form of an embedded zero
extern const char string_1842[];   // invalid conversion message

namespace hks {

struct rg_state;
struct RegexCapture;

__declspec(noalias) int rg_find(rg_state* state, const char* str, const size_t index, size_t len, size_t* startp, size_t* endp, RegexCapture* c);

// The first upvalue of the running C function as a userdata pointer.
inline void* upvalue_touserdata(lua_State* s)
{
    HksObject* o = &static_cast<HksCClosure*>(s->base[-1].v.p)->m_upvalues[0];
    unsigned int type = o->t & 0xf;
    if (type == LUA_TUSERDATA)
        return static_cast<HksUserdata*>(o->v.p) + 1;
    else if (type == LUA_TLIGHTUSERDATA)
        return o->v.p;
    return 0;
}

int string_format(lua_State* s);

// string.format: copies the format string, expanding each conversion with the matching argument; the
// conversions are recognised by the regex state kept in the function's first upvalue.
// src: PC_PDB_2019 0x141a40010
int string_format(lua_State* s)
{
    int top = static_cast<int>(s->top - s->base);
    size_t flen = 0;
    const char* format = luaL_checklstring(s, 1, &flen);
    int arg = 2;
    size_t i = 0;
    size_t s_index = 0;
    size_t e_index = 0;
    rg_state* rg = static_cast<rg_state*>(upvalue_touserdata(s));
    luaL_Buffer b;
    luaL_buffinit(s, &b);

    int start = 0;
    while (i <= flen) {
        while (format[i] != '%' && i < flen)
            ++i;
        if (start < static_cast<int>(i))
            luaL_addlstring(&b, format + start, i - start);
        if (i == flen)
            break;
        ++i;
        if (format[i] == '%') {
            start = static_cast<int>(i);
            ++i;
            continue;
        }
        if (format[i] == 'q') {
            size_t tlen = 0;
            size_t k = 0;
            luaL_argcheck(s, arg <= top, arg, "more arguments expected in string.format");
            const char* str = luaL_checklstring(s, arg, &tlen);
            luaL_addchar(&b, '"');
            for (; k < tlen; ++k) {
                char c = str[k];
                if (c == '\n' || c == '"' || c == '\\') {
                    luaL_addstring(&b, string_5);
                    luaL_addchar(&b, c);
                } else if (c == '\0') {
                    luaL_addstring(&b, string_5);
                    luaL_addstring(&b, string_1841);
                } else {
                    luaL_addchar(&b, c);
                }
            }
            luaL_addchar(&b, '"');
            ++arg;
            ++i;
        } else {
            if (!rg_find(rg, format, i, flen, &s_index, &e_index, 0) || i != s_index)
                return luaL_error(s, "Illegal %%%c at the end of the format", format[i]);
            char conversion = format[e_index - 1];
            size_t len = e_index - s_index + 1;
            len = len < 0x40 ? len : 0x3f;
            luaL_argcheck(s, arg <= top, arg, "more arguments expected in string.format");
            char format_string[0x40];
            memcpy(format_string, format + i - 1, len);
            format_string[len] = '\0';
            switch (conversion) {
            case 's':
                if (len == 2) {
                    luaL_checklstring(s, arg, 0);
                    hksi_lua_pushvalue(s, arg);
                    hkbInternal_luaL_addvalue(&b);
                } else {
                    char buffer[0x800];
                    int n = hkss_stringPrint(buffer, sizeof(buffer), format_string, luaL_checklstring(s, arg, 0));
                    luaL_addlstring(&b, buffer, n);
                }
                break;
            case 'c':
            case 'd':
            case 'i':
            case 'o':
            case 'u':
            case 'x':
            case 'X':
                luaL_addsize(&b, hkss_stringPrint(luaL_prepbuffer(&b), LUAL_BUFFERSIZE, format_string, luaL_checkinteger(s, arg)));
                break;
            case 'e':
            case 'E':
            case 'f':
            case 'g':
            case 'G':
            {
                float n = luaL_checknumber(s, arg);
                char* dest = luaL_prepbuffer(&b);
                luaL_addsize(&b, hkss_stringPrint(dest, LUAL_BUFFERSIZE, format_string, n));
            }
                break;
            default:
                return luaL_error(s, string_1842);
            }
            ++arg;
            i = e_index;
        }
        start = static_cast<int>(i);
    }
    hkbInternal_luaL_pushresult(&b);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_string_format

// @f4 0x141a40460
namespace ns_hkbInternal_hks_gmatch_iterator {
namespace hkbInternal {
struct UserData { char header[32]; };
struct HksClosure;
union HksValue {
    void* ptr;
    UserData* userdata;
    HksClosure* closure;
    float number;
};
struct HksObject {
    unsigned t;
    HksValue v;
    void* asUserData() const {
        unsigned type = t & 15;
        if (type == 7) return v.userdata + 1;
        if (type == 2) return v.ptr;
        return 0;
    }
};
struct HksClosure {
    char header[0x30];
    HksObject upvalues[1];
};
struct lua_State {
    char callState[72];
    struct ApiStack {
        HksObject *top, *base;
    } m_apistack;
    HksClosure* currentClosure() const { return m_apistack.base[-1].v.closure; }
    HksObject& upvalue(int index) const { return currentClosure()->upvalues[index - 1]; }
    void pushNumber(int value) {
        HksObject* dst = m_apistack.top;
        dst->v.number = float(value);
        dst->t = 3;
        m_apistack.top = dst + 1;
    }
};
namespace hks {
struct rg_state { char patternInfo[32]; int captures; };
struct RegexCapture { int start, end; };
}
float hks_obj_tonumber(lua_State*, const HksObject*);
const char* hks_obj_tolstring(lua_State*,HksObject*,size_t*);
void hksi_lua_pushlstring(lua_State*,const char*,size_t);
namespace hks {
int hkbInternal_hks_rg_find(rg_state*,const char*,size_t,size_t,size_t*,size_t*,RegexCapture*);
}
}
using namespace hkbInternal;
extern void hkbInternal_luaL_checkstack(lua_State*,int,const char*);
extern void hkbInternal_hks_obj_gc_write_barrier(lua_State*,HksClosure*,const HksObject*);
int hkbInternal_hks_gmatch_iterator(lua_State* s) {
    HksObject* args = s->currentClosure()->upvalues;
    size_t length = 0;
    hks::rg_state* state = static_cast<hks::rg_state*>(args[0].asUserData());
    const size_t index = static_cast<int>(hks_obj_tonumber(s, &args[1]));
    HksObject& source = s->upvalue(3);
    size_t start = index;
    const char* subject = hks_obj_tolstring(s, &source, &length);
    hks::RegexCapture* captures = state->captures ? static_cast<hks::RegexCapture*>(s->upvalue(4).asUserData()) : 0;
    size_t end = 0;
    if (hks::hkbInternal_hks_rg_find(state,subject,index,length,&start,&end,captures)) {
        int count = 1;
        const size_t first = start;
        size_t last = end;
        if (!captures) {
            hksi_lua_pushlstring(s, subject + first, last - first);
        } else {
            hkbInternal_luaL_checkstack(s,state->captures,0);
            for (int i=0; i<state->captures; ++i) {
                if (captures[i].end == -1)
                    s->pushNumber(captures[i].start + 1);
                else
                    hksi_lua_pushlstring(s,subject + captures[i].start,captures[i].end-captures[i].start);
            }
            count = state->captures;
        }
        if (first == last) ++last;
        s->pushNumber(static_cast<int>(last));
        HksObject* top = s->m_apistack.top - 1;
        s->upvalue(2) = *top;
        hkbInternal_hks_obj_gc_write_barrier(s,s->currentClosure(),top);
        s->m_apistack.top = top;
        return count;
    }
    HksObject* slot = s->m_apistack.top;
    slot->t = 0;
    s->m_apistack.top = slot + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_gmatch_iterator

// @f4 0x141a40690
namespace ns_hkbInternal_hks_string_gmatch {
// Script VM state and stack slot. Only the members this function touches.
namespace hkbInternal {

struct __declspec(align(8)) StackValue {
  int32_t tt;          // 0x00: value type tag
  int32_t reserved;    // 0x04
  float number;        // 0x08
  int32_t reserved2;   // 0x0c
};

struct lua_State {
  char reserved0[0x48];
  StackValue* top;     // 0x48: first free stack slot
  StackValue* base;    // 0x50: first argument of the running function
};

enum
{
  LUA_TNIL = 0,
  LUA_TNUMBER = 3
};

const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
void* lua_newuserdata(lua_State* L, size_t size);
int hkbInternal_hks_gmatch_iterator(lua_State* L);
void hks_pushcclosure(lua_State* L, int (*fn)(lua_State*), int nupvalues, const char* name, int line, int flags);

namespace hks {
struct rg_state {
  char reserved0[0x20];
  int32_t ncaptures;   // 0x20
};

rg_state* parse_pattern(lua_State* L, const char* pattern, size_t pattern_length, int init, char* buffer);

// Builds the iterator closure for string.gmatch: keeps the subject string, the
// compiled pattern and the current position as the closure's upvalues.
int string_gmatch(lua_State* s)  // src: PC_PDB_2019 0x141a40690
{
  StackValue* limit = s->base + 2;
  StackValue* top = s->top;

  while (top < limit) {
    top->tt = LUA_TNIL;
    ++top;
  }
  s->top = limit;

  luaL_checklstring(s, 1, 0);

  size_t pattern_length = 0;
  const char* pattern = luaL_checklstring(s, 2, &pattern_length);

  rg_state* state = parse_pattern(s, pattern, pattern_length, 0, 0);

  StackValue* init = s->top;
  init->number = 0.0f;
  init->tt = LUA_TNUMBER;
  s->top = init + 1;

  StackValue* dst = s->top;
  dst[0] = s->base[0];
  s->top = dst + 1;

  if (state->ncaptures != 0)
    lua_newuserdata(s, (size_t)state->ncaptures * 8);

  hks_pushcclosure(s, hkbInternal_hks_gmatch_iterator, state->ncaptures != 0 ? 4 : 3, "gmatch_iterator", 1, 0);

  return 1;
}
}  // namespace hks

}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_string_gmatch

// @f4 0x141a407a0
namespace ns_hkbInternal_hks_string_find_match {
namespace hkbInternal {
union HksValue {
  void *ptr;
  float number;
  int boolean;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
struct lua_State {
  char callState[72];
  struct ApiStack {
    HksObject *top;
    HksObject *base;
  } m_apistack;
  int toBoolean(int index) const {
    HksObject *value = m_apistack.base + index - 1;
    if (value >= m_apistack.top)
      return 0;
    const unsigned type = value->t & 15;
    if (!type || (type == 1 && !value->v.boolean))
      return 0;
    return 1;
  }
  void pushNumber(int value) {
    HksObject *dst = m_apistack.top;
    dst->v.number = float(value);
    dst->t = 3;
    m_apistack.top = dst + 1;
  }
};
namespace hks {
struct rg_state {
  char patternInfo[32];
  int captures;
};
struct RegexCapture {
  int start, end;
};
} // namespace hks
} // namespace hkbInternal
using namespace hkbInternal;
extern const char *hkbInternal_luaL_checklstring(lua_State *, int, size_t *);
extern int hkbInternal_luaL_optinteger(lua_State *, int, int);
extern hks::rg_state *hkbInternal_hks_parse_pattern(lua_State *, const char *, size_t, int,
                                    char *);
extern int hkbInternal_luaL_error(lua_State *, const char *, ...);
extern void *hkbInternal_lua_newuserdata(lua_State *, size_t);
extern int hkbInternal_hks_rg_find(hks::rg_state *, const char *, size_t, size_t,
                         size_t *, size_t *, hks::RegexCapture *);
extern void hkbInternal_hksi_lua_pushlstring(lua_State *, const char *, size_t);

int hkbInternal_hks_string_find_match(lua_State *s, int find) {
  size_t length = 0, patternLength = 0;
  const char *str = hkbInternal_luaL_checklstring(s, 1, &length);
  const char *pattern = hkbInternal_luaL_checklstring(s, 2, &patternLength);
  int init = hkbInternal_luaL_optinteger(s, 3, 1);
  size_t subjectSize = length;
  if (init < 0)
    init = static_cast<int>(subjectSize + init + 1);
  else if (!init)
    init = 1;
  int plain = 0;
  if (find) {
    HksObject *arg = s->m_apistack.base + 3;
    if (arg < s->m_apistack.top && (arg->t & 15) == 1)
      plain = s->toBoolean(4);
    else
      plain = hkbInternal_luaL_optinteger(s, 4, 0);
  }
  char buffer[0x828];
  hks::rg_state *state =
      hkbInternal_hks_parse_pattern(s, pattern, patternLength, plain, buffer);
  if (!state)
    return hkbInternal_luaL_error(s, "pattern parsing error");
  hks::RegexCapture *captures =
      state->captures ? static_cast<hks::RegexCapture *>(hkbInternal_lua_newuserdata(
                            s, state->captures * sizeof(hks::RegexCapture)))
                      : 0;
  size_t &start = length;
  size_t &end = patternLength;
  start = init;
  end = 0;
  int index = static_cast<int>(static_cast<unsigned>(init) - 1u);
  if (hkbInternal_hks_rg_find(state, str, index, subjectSize, &start, &end, captures)) {
    const size_t first = start, last = end;
    if (find) {
      s->pushNumber(static_cast<int>(first + 1));
      s->pushNumber(static_cast<int>(last));
    }
    if (captures) {
      for (int i = 0; i < state->captures; ++i) {
        if (captures[i].end != -1)
          hkbInternal_hksi_lua_pushlstring(s, str + captures[i].start,
                        captures[i].end - captures[i].start);
        else
          s->pushNumber(
              static_cast<int>(static_cast<unsigned>(captures[i].start) + 1u));
      }
      return state->captures + (find ? 2 : 0);
    }
    if (find)
      return 2;
    hkbInternal_hksi_lua_pushlstring(s, str + first, last - first);
    return 1;
  }
  HksObject *dst = s->m_apistack.top;
  dst->t = 0;
  s->m_apistack.top = dst + 1;
  return 1;
}
}   // namespace ns_hkbInternal_hks_string_find_match

// @f4 0x141a40a10
namespace ns_hkbInternal_hks_string_find {
void hkbInternal_hks_string_find_match(void*, int);

void hkbInternal_hks_string_find(void* apArg1)
{
    hkbInternal_hks_string_find_match(apArg1, 1);
}
}   // namespace ns_hkbInternal_hks_string_find

// @f4 0x141a40a20
namespace ns_hkbInternal_hks_string_match {
extern "C" int hkbInternal_hks_string_find_match(void* state, int match_case);

// src: PC_PDB_2019 0x141a40a20
int hkbInternal_hks_string_match(void* s) {
    return hkbInternal_hks_string_find_match(s, 0);
}
}   // namespace ns_hkbInternal_hks_string_match

// @f4 0x141a40a30
namespace ns_hkbInternal_hks_addStringRepl {
struct Local;

extern "C" __declspec(dllimport) int isdigit(int c);

struct Object;

struct HksObject
{
    int32_t type;
    uint32_t unk04;
    float number;
    uint32_t unk0c;
};

struct StackSlot
{
    uint8_t unk00[0x20];
    HksObject object;
};

struct LuaState
{
    uint8_t unk00[0x48];
    HksObject* stackTop;
    StackSlot* slot;
};

struct Argument
{
    int32_t start;
    int32_t end;
};

struct FormatInfo
{
    uint8_t unk00[0x20];
    int32_t count;
};

const char* hkbInternal_hks_obj_tolstring(LuaState* state, HksObject* object, uint64_t* length);
void hkbInternal_luaL_addchar(Local*,uint8_t);
void hkbInternal_luaL_addlstring(Object* buffer, const char* text, uint64_t length);
void hkbInternal_luaL_addvalue(Object* buffer);

int hkbInternal_hks_addStringRepl(LuaState* state, const char* base, Object* buffer,
                  Argument* args, uint64_t startOffset, uint64_t endOffset,
                  FormatInfo* info)
{
    uint64_t i = 0;
    const char* text;
    uint64_t length;
    uint64_t capturedLength = 0;

    HksObject* object = &state->slot->object;
    if (object < state->stackTop)
    {
        text = hkbInternal_hks_obj_tolstring(state, object, &capturedLength);
        length = capturedLength;
        if (length != 0)
        {
            do
            {
                unsigned char c = (unsigned char)text[i];
                if (c == '%')
                {
                    ++i;
                    if (i >= length)
                        return 0;

                    if (isdigit((int)(signed char)text[i]))
                    {
                        int digit = (int)(signed char)text[i] - '0';
                        if (digit == 0 || args == 0)
                        {
                            hkbInternal_luaL_addlstring(buffer, startOffset + base, endOffset - startOffset);
                            continue;
                        }

                        if (digit > (&info->count)[0])
                            return 0;

                        int32_t end = (&args[digit - 1].end)[0];
                        if (end == -1)
                        {
                            int32_t first = (&args[digit - 1].start)[0];
                            HksObject* target = state->stackTop;
                            int32_t number = first + 1;
                            target->type = 3;
                            target->number = (float)number;
                            state->stackTop = target + 1;
                            hkbInternal_luaL_addvalue(buffer);
                        }
                        else
                        {
                            int32_t first = (&args[digit - 1].start)[0];
                            hkbInternal_luaL_addlstring(buffer, first + base, (uint64_t)(int64_t)(end - first));
                        }
                    }
                    else
                    {
                        hkbInternal_luaL_addchar((Local*)buffer, (char)(unsigned char)text[i]);
                    }
                }
                else
                {
                    hkbInternal_luaL_addchar((Local*)buffer, (char)c);
                }
            } while (++i < length);
        }
    }
    return 1;
}
}   // namespace ns_hkbInternal_hks_addStringRepl

// @f4 0x141a40b90
namespace ns_hkbInternal_hks_addTableRepl {
namespace hkbInternal {
// A tagged script value: the type tag, then the payload (a number for type 3).
struct HksObject
{
    union { int tt; unsigned long long tagWord; };
    union { float num; unsigned long long valueWord; };
};
struct lua_State
{
    char stateData[0x48];
    HksObject* top;
    HksObject* base;
};
struct luaL_Buffer;
// A pattern capture: its start offset and end offset, or end -1 for a position capture.
struct HksRange
{
    int start;
    int end;
};
extern "C" void hkbInternal_hksi_lua_pushlstring(  // hksi_lua_pushlstring
    lua_State* s, const char* str, unsigned long long len);
extern "C" HksObject hkbInternal_hks_obj_gettable(  // hks_obj_gettable
    lua_State* s, HksObject t, const HksObject* k);
extern "C" void hkbInternal_luaL_addvalue(  // luaL_addvalue
    luaL_Buffer* b);
extern "C" void hkbInternal_luaL_addlstring(  // luaL_addlstring
    luaL_Buffer* b, const char* str, unsigned long long len);
namespace hks {
// src: PC_PDB_2019 0x141a40b90
// gsub replacement through a table: looks up the capture (or the whole match) and appends the value,
// or the original text when the value is not a string or number.
void addTableRepl(lua_State* s, const char* str, luaL_Buffer* b, const HksRange* c, unsigned long long init, unsigned long long end)
{
    if (!c)
        hkbInternal_hksi_lua_pushlstring(s, str + init, end - init);
    else if (c->end == -1)
    {
        HksObject* o = s->top;
        int position = c->start + 1;
        o->tt = 3;
        o->num = (float)position;
        s->top = o + 1;
    }
    else
        hkbInternal_hksi_lua_pushlstring(s, str + c->start, c->end - c->start);
    HksObject* key = s->top - 1;
    HksObject result = hkbInternal_hks_obj_gettable(s, s->base[2], key);
    *(s->top - 1) = result;
    HksObject* value = s->top - 1;
    if (value >= s->base && (unsigned)((value->tt & 0xf) - 3) <= 1)
        hkbInternal_luaL_addvalue(b);
    else
    {
        s->top--;
        hkbInternal_luaL_addlstring(b, str + init, end - init);
    }
}
}}
}   // namespace ns_hkbInternal_hks_addTableRepl

// @f4 0x141a40cb0
namespace ns_hkbInternal_hks_addFunRepl {
namespace hkbInternal {
struct lua_State;
struct luaL_Buffer;
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void luaL_addlstring(luaL_Buffer* b, const char* str, size_t len);
}

void hkbInternal_lua_call(hkbInternal::lua_State* s, int nargs, int nresults);
void hkbInternal_luaL_addvalue(hkbInternal::luaL_Buffer* b);

namespace hkbInternal {
namespace hks {

struct HksObject {
    uint32_t type;
    uint32_t pad04;
    union {
        float number;
        int32_t boolean;
        void* object;
    } value;
};

struct LuaState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* top;
    HksObject* base;
};

struct Capture {
    int32_t startp;
    int32_t endp;
};

struct RegexState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int32_t numCaptures;
};

inline HksObject* index2adr(LuaState* s, int idx) {
    if (idx > 0) {
        return s->base + (idx - 1);
    }
    return s->top + idx;
}

inline void pushValue(LuaState* s, int idx) {
    HksObject* src = index2adr(s, idx);
    HksObject* dst = s->top;
    *dst = *src;
    s->top = dst + 1;
}

inline bool toBoolean(LuaState* s, int idx) {
    HksObject* o = index2adr(s, idx);
    return o >= s->base && (o->type & 0xf) != 0 &&
        ((o->type & 0xf) != 1 || o->value.boolean != 0);
}

inline void popTop(LuaState* s, int n) {
    s->top += -n;
}

// src: PC_PDB_2019 0x141a40cb0
void addFunRepl(
    LuaState* s,
    const char* str,
    luaL_Buffer* b,
    const Capture* c,
    size_t init,
    size_t end,
    const RegexState* start)
{
    pushValue(s, 3);

    int32_t numArgs;
    if (c == 0) {
        hksi_lua_pushlstring(reinterpret_cast<lua_State*>(s), str + init, end - init);
        numArgs = 1;
    } else {
        for (int32_t i = 0; i < start->numCaptures; ++i) {
            if (c[i].endp == -1) {
                HksObject* dst = s->top;
                dst->value.number = static_cast<float>(c[i].startp + 1);
                dst->type = 3;
                s->top = dst + 1;
            } else {
                hksi_lua_pushlstring(
                    reinterpret_cast<lua_State*>(s),
                    str + c[i].startp,
                    static_cast<int64_t>(c[i].endp - c[i].startp));
            }
        }
        numArgs = start->numCaptures;
    }

    hkbInternal_lua_call(reinterpret_cast<lua_State*>(s), numArgs, 1);

    if (toBoolean(s, -1)) {
        hkbInternal_luaL_addvalue(b);
        return;
    }

    popTop(s, 1);
    luaL_addlstring(b, str + init, end - init);
}

}
}
}   // namespace ns_hkbInternal_hks_addFunRepl

// @f4 0x141a40e00
namespace ns_hkbInternal_hks_string_gsub {
namespace hkbInternal
{
// src: reasoned names for the script value tag and payload.
struct HksObject
{
    int type;
    union
    {
        void* object;
        float number;
    } value;
};

namespace hks
{
struct HksGlobal;
struct ActivationRecord;
struct hksInstruction;

struct ApiStack // src: PC_PDB_2019
{
    HksObject* stack;
    HksObject* top;
    HksObject* base;
};

struct CallStack // src: PC_PDB_2019
{
    ActivationRecord* records;
    ActivationRecord* lastRecord;
    ActivationRecord* current;
    const hksInstruction* currentInstruction;
};
} // namespace hks

// src: PC_PDB_2019 type name and reasoned stack field names.
struct lua_State
{
    size_t gcFlags;
    void* gcNext;
    unsigned int bytecodeSharingMode;
    unsigned int cClosureCount;
    hks::HksGlobal* global;
    hks::CallStack callStack;
    hks::ApiStack apiStack;
};

// src: Lua auxiliary library buffer layout.
struct luaL_Buffer
{
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

const char* luaL_checklstring(lua_State* s, int arg, size_t* len);
const char* hks_obj_tolstring(lua_State* s, HksObject* object, size_t* len);
int luaL_optinteger(lua_State* s, int arg, int defaultValue);
void luaL_argcheck(lua_State* s, int condition, int arg, const char* message);
int luaL_error(lua_State* s, const char* format, ...);
void* lua_newuserdata(lua_State* s, size_t size);
void luaL_buffinit(lua_State* s, luaL_Buffer* buffer);
void luaL_addlstring(luaL_Buffer* buffer, const char* text, size_t len);

namespace hks
{
// src: PC_PDB_2019 type name and reasoned regex data field names.
struct rg_state
{
    const char* pattern;
    const void* instructions;
    const void* characterClasses;
    const void* captureInfo;
    int captureCount;
};

struct RegexCapture;
struct Capture;
struct RegexState;
struct LuaState;

// src: reasoned names for the match range endpoints.
struct MatchRange
{
    int begin;
    int end;
};

// src: reasoned names for the replacement argument's script type.
enum ReplacementType
{
    NoValue = -1,
    Nil = 0,
    Number = 3,
    String = 4,
    Table = 5,
    Function = 6,
    NativeFunction = 9,
    NativeClosure = 10,
    Structure = 12
};

rg_state* parse_pattern(lua_State* s, const char* pattern, size_t len, int flags, char* buffer);
int rg_find(rg_state* regex, const char* text, size_t init, const size_t len, size_t* begin, size_t* end, RegexCapture* captures);
void addFunRepl(LuaState* s, const char* text, luaL_Buffer* buffer, const Capture* captures, size_t begin, size_t end,
                const RegexState* regex);
} // namespace hks

struct HksRange;
namespace hks
{
void addTableRepl(lua_State* s, const char* text, luaL_Buffer* buffer, const HksRange* captures, size_t begin, size_t end);
} // namespace hks
} // namespace hkbInternal

int hkbInternal_hks_addStringRepl(hkbInternal::lua_State* s, const char* text, hkbInternal::luaL_Buffer* buffer,
                 const hkbInternal::hks::RegexCapture* captures, size_t begin, size_t end,
                 const hkbInternal::hks::rg_state* regex);
void hkbInternal_luaL_pushresult(hkbInternal::luaL_Buffer* buffer);

namespace hkbInternal
{
namespace hks
{
// src: PC_PDB_2019 0x141a40e00
int string_gsub(lua_State* s)
{
    size_t len = 0;
    size_t pattern_length = 0;
    const char* text = luaL_checklstring(s, 1, &len);
    const char* pattern = luaL_checklstring(s, 2, &pattern_length);

    HksObject* replacement = s->apiStack.base + 2;
    int replacementType;
    if (replacement >= s->apiStack.top)
        replacementType = NoValue;
    else
    {
        int type = replacement->type & 0xf;
        replacementType = static_cast<unsigned int>(type - NativeFunction) > NativeClosure - NativeFunction ? type : Function;
    }

    const int limit = luaL_optinteger(s, 4, INT_MAX);
    int remaining = limit;
    luaL_argcheck(s, (replacementType >= Number && replacementType <= Function) || replacementType == Structure, 3,
                 "table, struct, string, or function expected");

    HksObject* newTop = s->apiStack.base + 3;
    for (HksObject* slot = s->apiStack.top; slot < newTop; ++slot)
        slot->type = Nil;
    s->apiStack.top = newTop;

    char tempBuffer[0x830];
    rg_state* regex = parse_pattern(s, pattern, pattern_length, 0, tempBuffer);
    if (!regex)
        return luaL_error(s, "Pattern parsing error: %s", pattern);

    RegexCapture* captures = regex->captureCount
                                 ? static_cast<RegexCapture*>(lua_newuserdata(s, regex->captureCount * sizeof(MatchRange)))
                                 : 0;
    luaL_Buffer b;
    luaL_buffinit(s, &b);

    size_t init = 0;
    size_t begin = 0;
    size_t& end = pattern_length;
    end = 0;
    size_t copied = 0;
    while (rg_find(regex, text, init, len, &begin, &end, captures) && remaining)
    {
        const size_t start = begin;
        if (copied < start)
            luaL_addlstring(&b, text + copied, start - copied);

        size_t matchEnd;
        switch (replacementType)
        {
        case Number:
            replacement = s->apiStack.base + 2;
            if (replacement < s->apiStack.top)
                hks_obj_tolstring(s, replacement, 0);
            // Fall through.
        case String:
            matchEnd = end;
            if (!hkbInternal_hks_addStringRepl(s, text, &b, captures, start, matchEnd, regex))
                return luaL_error(s, "invalid Capture index");
            break;
        case Table:
        case Structure:
            matchEnd = end;
            addTableRepl(s, text, &b, reinterpret_cast<const HksRange*>(captures), start, matchEnd);
            break;
        default:
            matchEnd = end;
            addFunRepl(reinterpret_cast<LuaState*>(s), text, &b, reinterpret_cast<const Capture*>(captures), start, matchEnd,
                       reinterpret_cast<const RegexState*>(regex));
            break;
        }

        --remaining;
        copied = matchEnd;
        if (start == matchEnd)
            end = ++matchEnd;
        init = matchEnd;
    }

    luaL_addlstring(&b, text + copied, len - copied);
    hkbInternal_luaL_pushresult(&b);
    HksObject* result = s->apiStack.top;
    result->type = Number;
    result->value.number = static_cast<float>(limit - remaining);
    s->apiStack.top = result + 1;
    return 2;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_string_gsub

// @f4 0x141a41160
namespace ns_hkbInternal_hks_adjust_index {
// Normalises a [start, end] index pair against a length (negative indices count from the end), clamping start >= 1 and end < length.
void hkbInternal_hks_adjust_index(int* piStart, int* piEnd, int iLength) {
    if (*piStart < 0)
        *piStart += iLength;
    if (*piEnd < 0)
        *piEnd += iLength;
    if (*piStart < 1)
        *piStart = 1;
    if (*piEnd >= iLength)
        *piEnd = iLength - 1;
}
}   // namespace ns_hkbInternal_hks_adjust_index

// @f4 0x141a411a0
namespace ns_hkbInternal_hks_string_byte {
namespace hkbInternal
{
    enum HksObjectType
    {
        HKS_TNUMBER = 3
    };

    union HksValue
    {
        void* pointer;
        float number;
    };

    struct HksObject
    {
        HksObjectType type;
        HksValue value;
    };

    struct hksInstruction;

    namespace hks
    {
        struct GenericChunkHeader
        {
            size_t m_flags;
        };

        struct ChunkHeader : GenericChunkHeader
        {
            ChunkHeader* m_next;
        };

        struct HksGlobal;

        struct CallStack
        {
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
        };
    }

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    const char* luaL_checklstring(lua_State* s, int index, size_t* length);
    int luaL_optinteger(lua_State* s, int index, int fallback);
    void luaL_checkstack(lua_State* s, int count, const char* message);

    namespace hks
    {
        // adjust_index only reads and writes the two indexes it is given.
        // Q14: noalias lets the caller keep the two locals in memory between the calls, as the original does.
        __declspec(noalias) void hkbInternal_hks_adjust_index(int& first, int& last, int limit);

        inline void pushinteger(lua_State* s, int v)
        {
            HksObject* top = s->m_apistack.top;
            top->type = HKS_TNUMBER;
            top->value.number = static_cast<float>(v);
            s->m_apistack.top = top + 1;
        }

        // src: PC_PDB_2019 0x141a411a0
        int string_byte(lua_State* s)
        {
            int j;
            size_t len = 0;
            const char* str = luaL_checklstring(s, 1, &len);
            int i = luaL_optinteger(s, 2, 1);
            j = luaL_optinteger(s, 3, i);
            hkbInternal_hks_adjust_index(i, j, static_cast<int>(len) + 1);
            const ptrdiff_t first = i;
            if (j >= static_cast<int>(first))
            {
                const int count = j - static_cast<int>(first) + 1;
                luaL_checkstack(s, count, nullptr);
                // Q14: the loop is entered only while the start index has not passed the end index.
                if (static_cast<int>(first) <= j)
                {
                    const char* cursor = str + (first - 1);
                    ptrdiff_t remaining = count;
                    do
                    {
                        pushinteger(s, static_cast<unsigned char>(*cursor++));
                    } while (--remaining != 0);
                }
                return count;
            }
            return 0;
        }
    }
}
}   // namespace ns_hkbInternal_hks_string_byte

// @f4 0x141a41290
namespace ns_hkbInternal_hks_string_char {
struct Owner_141a41290
{
    uint8_t unk00[0x48];
    uint8_t* begin;
    uint8_t* end;
};

struct Local_141a41290
{
    uint8_t data[0x220];
};

void hkbInternal_luaL_buffinit(Owner_141a41290* owner, Local_141a41290* local);
bool hkbInternal_luaL_checkinteger(Owner_141a41290* owner, int index);
void hkbInternal_luaL_addchar(Local_141a41290* local, uint8_t value);
void hkbInternal_luaL_pushresult(Local_141a41290* local);

int hkbInternal_hks_string_char(Owner_141a41290* owner)
{
    int count = (int)((owner->begin - owner->end) >> 4);
    Local_141a41290 local;
    hkbInternal_luaL_buffinit(owner, &local);

    for (int index = 1; index <= count; ++index)
    {
        bool value = hkbInternal_luaL_checkinteger(owner, index);
        hkbInternal_luaL_addchar(&local, value);
    }

    hkbInternal_luaL_pushresult(&local);
    return 1;
}
}   // namespace ns_hkbInternal_hks_string_char

// @f4 0x141a41310
namespace ns_hkbInternal_hks_string_rep {
namespace hkbInternal {

struct lua_State;

struct luaL_Buffer {
    char data[0x218];
};

namespace hks {

extern "C" const char* hkbInternal_luaL_checklstring(lua_State* L, int idx, unsigned __int64* len);
extern "C" unsigned int hkbInternal_luaL_checkinteger(lua_State* L, int idx);
extern "C" void hkbInternal_luaL_buffinit(lua_State* L, luaL_Buffer* B);
extern "C" void hkbInternal_luaL_addlstring(luaL_Buffer* B, const char* s, unsigned __int64 len);
extern "C" void hkbInternal_luaL_pushresult(luaL_Buffer* B);

// src: PC_PDB_2019 0x141a41310
__int64 string_rep(lua_State* s)
{
    luaL_Buffer b;
    unsigned __int64 len = 0;
    const char* str = hkbInternal_luaL_checklstring(s, 1, &len);
    unsigned int repeat = hkbInternal_luaL_checkinteger(s, 2);
    hkbInternal_luaL_buffinit(s, &b);
    if ((int)repeat > 0)
    {
        __int64 i = repeat;
        unsigned __int64 n = len;
        do
        {
            hkbInternal_luaL_addlstring(&b, str, n);
            --i;
        }
        while (i != 0);
    }
    hkbInternal_luaL_pushresult(&b);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_string_rep

// @f4 0x141a413b0
namespace ns_hkbInternal_hks_string_len {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;
    char const * luaL_checklstring(lua_State *state, int index, uint64_t *length);
}

struct Writer
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    float unknown008;
    uint8_t unknown00c[4];
};

struct Object
{
    uint8_t unknown000[0x48];
    Writer* writer;
};

int hkbInternal_hks_string_len(hkbInternal::lua_State* state)
{
    Object* object = (Object*)state;
    uint64_t length = 0;
    hkbInternal::luaL_checklstring(state, 1, &length);
    Writer* writer = object->writer;
    float value = (float)(int32_t)length;
    writer->unknown000 = 3;
    writer->unknown008 = value;
    object->writer = writer + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_string_len

// @f4 0x141a41410
namespace ns_hkbInternal_hks_string_sub {
extern const char string_2[];   // ""

namespace hkbInternal
{
struct HksObject
{
    unsigned int t;
    void* v;
};

struct lua_State
{
    unsigned char m_header[0x48];
    HksObject* top;
    HksObject* base;
};

const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
int luaL_checkinteger(lua_State* s, int narg);
int luaL_optinteger(lua_State* s, int narg, int def);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks
{
// hkbInternal::hks: clamps a 1-based [start, end] substring range to a string of length - 1 characters (0x141a41160)
void hkbInternal_hks_adjust_index(int* start, int* end, int length);

inline void settop(lua_State* s, int idx)
{
    HksObject* newTop = s->base + idx;
    for (HksObject* o = s->top; o < newTop; ++o)
        o->t = 0;
    s->top = newTop;
}

// src: PC_PDB_2019 0x141a41410
int string_sub(lua_State* s)
{
    const char* str;
    size_t length;
    // Q14: Reuse the string-length slot for the end index after reading the length.
    union {
        size_t stringLength;
        int end;
    } range;
    // Q14: The original start index occupies the low word of an eight-byte stack slot.
    union { int start; size_t indexStorage; };
    {
        range.stringLength = 0;
        str = luaL_checklstring(s, 1, &range.stringLength);
        start = luaL_checkinteger(s, 2);
        length = range.stringLength;
    }
    range.end = luaL_optinteger(s, 3, static_cast<int>(length));
    settop(s, 1);
    hkbInternal_hks_adjust_index(&start, &range.end, static_cast<int>(length) + 1);
    if (range.end >= start)
        hksi_lua_pushlstring(s, str + start - 1, range.end - start + 1);
    else
        hksi_lua_pushlstring(s, string_2, 0);
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_string_sub

// @f4 0x141a414e0
namespace ns_hkbInternal_hks_stringChangeCase {
void* hkbInternal_luaL_addchar(void*, int);
void* hkbInternal_luaL_buffinit(void*, void*);
void* hkbInternal_luaL_checklstring(void*, int, void*);
void* hkbInternal_luaL_pushresult(void*);

int hkbInternal_hks_stringChangeCase(void* apArg1, void* apArg2)
{
    void* tmp;
    unsigned char tmp2[544];
    tmp = 0;
    void* result = hkbInternal_luaL_checklstring(apArg1, 0 + 1, &tmp);
    hkbInternal_luaL_buffinit(apArg1, tmp2);
    __int64 value7 = 0;
    void* value8 = tmp;
    if (tmp != 0)
    {
        void* value3 = tmp;
        __int64 cur = 0;
        do
        {
            int result3 = ((int (*)(int))apArg2)(((signed char*)result)[cur]);
            hkbInternal_luaL_addchar(tmp2, result3);
            cur = cur + 1;
        } while (((unsigned __int64)(cur)) < (unsigned __int64)value3);
        value7 = cur;
        value8 = value3;
    }
    hkbInternal_luaL_pushresult(tmp2);
    return 1;
}
}   // namespace ns_hkbInternal_hks_stringChangeCase

// @f4 0x141a41580
namespace ns_hkbInternal_hks_toUpperWrapper {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*imp_toupper)(void);

void hkbInternal_hks_toUpperWrapper(void)
{
    imp_toupper();
    return;
}
}   // namespace ns_hkbInternal_hks_toUpperWrapper

// @f4 0x141a41590
namespace ns_hkbInternal_hks_string_upper {
void hkbInternal_hks_stringChangeCase(void*, void (*)());
void hkbInternal_hks_toUpperWrapper();

void hkbInternal_hks_string_upper(void* apArg1)
{
    hkbInternal_hks_stringChangeCase(apArg1, hkbInternal_hks_toUpperWrapper);
}
}   // namespace ns_hkbInternal_hks_string_upper

// @f4 0x141a415b0
namespace ns_hkbInternal_hks_toLowerWrapper {
extern void (*imp_tolower)(void);

void hkbInternal_hks_toLowerWrapper(void)
{
    imp_tolower();
    return;
}
}   // namespace ns_hkbInternal_hks_toLowerWrapper

// @f4 0x141a415c0
namespace ns_hkbInternal_hks_string_lower {
void hkbInternal_hks_stringChangeCase(void*, void (*)());
void hkbInternal_hks_toLowerWrapper();

void hkbInternal_hks_string_lower(void* apArg1)
{
    hkbInternal_hks_stringChangeCase(apArg1, hkbInternal_hks_toLowerWrapper);
}
}   // namespace ns_hkbInternal_hks_string_lower

// @f4 0x141a415e0
namespace ns_hkbInternal_hks_string_reverse {
struct HksLuaState;
struct HksLuaBuffer {
    char data[0x220];
};

extern "C" const char* hkbInternal_luaL_checklstring(HksLuaState* L, int arg, uint64_t* len);
extern "C" void hkbInternal_luaL_buffinit(HksLuaState* L, HksLuaBuffer* B);
extern "C" void hkbInternal_luaL_addchar(HksLuaBuffer* B, char c);
extern "C" int hkbInternal_luaL_pushresult(HksLuaBuffer* B);

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a415e0
int string_reverse(HksLuaState* s)
{
    uint64_t len = 0;
    HksLuaBuffer b;
    const char* str = hkbInternal_luaL_checklstring(s, 1, &len);
    hkbInternal_luaL_buffinit(s, &b);
    const char* p = str + len - 1;
    if (p >= str) {
        do {
            hkbInternal_luaL_addchar(&b, *p);
            --p;
        } while (p >= str);
    }
    hkbInternal_luaL_pushresult(&b);
    return 1;
}

}
}
}   // namespace ns_hkbInternal_hks_string_reverse

// @f4 0x141a41670
namespace ns_hkbInternal_hks_dump_writer {
void hkbInternal_luaL_addlstring(void*, void*, void*, void*);

int hkbInternal_hks_dump_writer(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    hkbInternal_luaL_addlstring(apArg4, apArg2, apArg3, apArg4);
    return 0;
}
}   // namespace ns_hkbInternal_hks_dump_writer

// @f4 0x141a41690
namespace ns_hkbInternal_hks_string_dump {
struct Local_141a41290;
struct Owner_141a41290;
struct Owner_141a41730;

struct Slot {
    uint32_t value;
    uint8_t unk04[0x0c];
};

struct Context {
    uint8_t unk00[0x48];
    Slot* current;
    Slot* last;
};

struct Local_141a41690 {
    uint8_t data[0x220];
};

extern char hkbInternal_hks_dump_writer_address[];
extern const char string_1843[];
void hkbInternal_luaL_checktype(Owner_141a41730*,int,int);
void hkbInternal_luaL_buffinit(Owner_141a41290*,Local_141a41290*);
int hkbInternal_lua_dump(Context* ctx, const void* callback, Local_141a41690* local);
int hkbInternal_luaL_error(Context* ctx, const char* message);
void hkbInternal_luaL_pushresult(Local_141a41290*);

int hkbInternal_hks_string_dump(Context* ctx)
{
    int count = 1;
    hkbInternal_luaL_checktype((Owner_141a41730*)ctx, count, count + 5);

    Slot* last = ctx->last;
    Slot* slot = ctx->current;
    Slot* end = last + 1;
    while (slot < end) {
        slot->value = 0;
        ++slot;
    }
    ctx->current = end;

    Local_141a41690 local;
    hkbInternal_luaL_buffinit((Owner_141a41290*)ctx, (Local_141a41290*)&local);
    if (hkbInternal_lua_dump(ctx, hkbInternal_hks_dump_writer_address, &local))
        return hkbInternal_luaL_error(ctx, string_1843);
    hkbInternal_luaL_pushresult((Local_141a41290*)&local);
    return 1;
}
}   // namespace ns_hkbInternal_hks_string_dump

// @f4 0x141a41730
namespace ns_hkbInternal_hks_struct_totable {
struct Object {
    uint32_t kind;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

struct Owner_141a41730 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Object* end;
    Object* current;
};

void hkbInternal_luaL_checkany(Owner_141a41730* owner, int mode);
void hkbInternal_hksL_totable(Owner_141a41730* owner, uint32_t flags);
void hkbInternal_luaL_checktype(Owner_141a41730* owner, int count, int total);

int hkbInternal_hks_struct_totable(Owner_141a41730* owner)
{
    int mode = 1;
    hkbInternal_luaL_checkany(owner, mode);

    Object* current = owner->current;
    if (current < owner->end)
    {
        uint32_t flags = current->kind & 0xf;
        if (flags == 0xc)
        {
            hkbInternal_hksL_totable(owner, flags);
            return 1;
        }
    }

    int count = 1;
    hkbInternal_luaL_checktype(owner, count, count + 4);
    return 1;
}
}   // namespace ns_hkbInternal_hks_struct_totable

// @f4 0x141a41790
namespace ns_hkbInternal_hks_struct_name {
extern void hkbInternal_luaL_checktype(uint64_t, uint64_t, uint64_t);

uint64_t hkbInternal_hks_struct_name(int64_t argument1)
{
  hkbInternal_luaL_checktype((uint64_t)(argument1), (uint64_t)(1), (uint64_t)(0xc));
  *(uint64_t *)(*(int64_t *)(argument1 + 0x50) + 8) =
       *(uint64_t *)
        (*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x50) + 8) + 0x18) + 0x18);
  **(uint32_t **)(argument1 + 0x50) = 4;
  return 1;
}
}   // namespace ns_hkbInternal_hks_struct_name

// @f4 0x141a417e0
namespace ns_hkbInternal_hks_struct_isdefined {
namespace hkbInternal {

struct lua_State;

namespace hks {
class InternString;
class StructProto;
namespace StructUtil {
const StructProto* findProto(lua_State* s, InternString* name);
}
} // namespace hks

const char* luaL_checklstring(lua_State* s, int narg, unsigned __int64* len);

enum HksObjectType {
    TBOOLEAN = 1
};

union HksValue {
    hks::InternString* str;
    int boolean;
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

namespace hks {

int struct_isdefined(lua_State* s);

// src: PC_PDB_2019 0x141a417e0
int struct_isdefined(lua_State* s) {
    luaL_checklstring(s, 1, 0);
    HksObject* base = s->m_apistack.base;
    hks::InternString* name = base->v.str;
    bool defined = StructUtil::findProto(s, name) != 0;
    HksObject* top = s->m_apistack.top;
    top->t = TBOOLEAN;
    top->v.boolean = defined ? 1 : 0;
    s->m_apistack.top = top + 1;
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_struct_isdefined

// @f4 0x141a41840
namespace ns_hkbInternal_hks_struct_describe {
namespace hkbInternal
{
    namespace hks
    {
        class InternString
        {
        public:
            uint64_t m_lengthbits;
            uint32_t m_hash;
            uint32_t m_refCount;
            uint32_t m_flags;
            char m_data[1];
        };

        struct StructSlot
        {
            InternString* m_name;
            uint16_t m_structId;
            uint8_t m_type;
            uint8_t m_pad0b;
            uint32_t m_inherited;
            uint32_t m_location;
            uint32_t m_pad14;
        };

        class StructProto
        {
        public:
            uint64_t m_numSlots;
            uint32_t m_hasMeta;
            uint32_t m_isProxy;
            uint32_t m_pad10;
            uint16_t m_vmid;
            uint16_t m_pad16;
            InternString* m_name;
            StructSlot m_slots[1];

            const StructSlot& MetaSlot() const { return m_slots[1]; }
        };
    }

    struct HksObject
    {
        int32_t t;
        int32_t pad04;
        union
        {
            void* ptr;
            float number;
            int32_t boolean;
            hks::InternString* str;
        } v;
    };

    struct lua_State
    {
        uint8_t m_header[0x48];
        HksObject* m_top;
        HksObject* m_base;
    };
}

using hkbInternal::lua_State;
using hkbInternal::HksObject;
using hkbInternal::hks::InternString;
using hkbInternal::hks::StructProto;
using hkbInternal::hks::StructSlot;

const char* hkbInternal_luaL_checklstring(lua_State* s, int index, size_t* length);
const StructProto* hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_hkbInternal_hks_InternString(lua_State* s, InternString* name);
const StructProto* hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int(lua_State* s, unsigned int id);
int hkbInternal_luaL_error(lua_State* s, const char* format, ...);
void hkbInternal_lua_createtable(lua_State* s, int narray, int nrec);
void hkbInternal_lua_concat(lua_State* s, int n);
void hkbInternal_hksi_lua_pushlstring(lua_State* s, const char* str, size_t length);
void hkbInternal_hksi_lua_setfield(lua_State* s, int index, const char* key);
void hkbInternal_hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

extern const char* hkbInternal_hks_s_compilerTypeName_2[];

namespace
{
    inline const char* getstr(const InternString* str)
    {
        return str->m_data;
    }

    inline void pushnil(lua_State* s)
    {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    }

    inline void pushstring(lua_State* s, const char* str)
    {
        if (str == 0)
            pushnil(s);
        else
            hkbInternal_hksi_lua_pushlstring(s, str, strlen(str));
    }

    inline void pushboolean(lua_State* s, int value)
    {
        HksObject* top = s->m_top;
        top->v.boolean = value != 0;
        top->t = 1;
        s->m_top = top + 1;
    }

    inline void removeAt(lua_State* s, int index)
    {
        HksObject* top = s->m_top;
        for (int i = index; i < 0; ++i)
            top[i] = top[i + 1];
        s->m_top = top - 1;
    }
}

namespace hkbInternal
{
    namespace hks
    {
        // src: PC_PDB_2019 0x141a41840
        // Builds a table describing a registered structure: name, proxy flag, vm id, meta type and slot types.
        int struct_describe(lua_State* s)
        {
            hkbInternal_luaL_checklstring(s, 1, 0);
            const StructProto* proto = hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_hkbInternal_hks_InternString(s, s->m_base->v.str);
            if (proto == 0)
                return hkbInternal_luaL_error(s, "Structure '%s' is not defined.", getstr(s->m_base->v.str));

            hkbInternal_lua_createtable(s, 0, 0);
            pushstring(s, getstr(proto->m_name));
            hkbInternal_hksi_lua_setfield(s, 2, "__name");
            if (proto->m_isProxy != 0)
            {
                pushboolean(s, 1);
                hkbInternal_hksi_lua_setfield(s, 2, "__proxytable");
            }
            {
                HksObject* top = s->m_top;
                top->v.number = (float)proto->m_vmid;
                top->t = 3;
                s->m_top = top + 1;
            }
            hkbInternal_hksi_lua_setfield(s, 2, "__vmid");
            if (proto->m_hasMeta != 0)
            {
                uint8_t metaType = proto->MetaSlot().m_type;
                if (metaType == 12)
                {
                    hkbInternal_hksi_lua_pushlstring(s, "structure ", 10);
                    pushstring(s, getstr(hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int(s, proto->MetaSlot().m_structId)->m_name));
                    hkbInternal_lua_concat(s, 2);
                }
                else if (metaType == 5)
                    pushstring(s, "table");
                else
                    pushstring(s, "object");
                hkbInternal_hksi_lua_setfield(s, 2, "__meta");
            }

            for (unsigned int i = 0; i < proto->m_numSlots; ++i)
            {
                const StructSlot& slot = proto->m_slots[i];
                if (slot.m_inherited == 0)
                {
                    pushstring(s, getstr(slot.m_name));
                    uint8_t type = slot.m_type;
                    if (type == 12)
                    {
                        hkbInternal_hksi_lua_pushlstring(s, "structure ", 10);
                        pushstring(s, getstr(hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_u_int(s, slot.m_structId)->m_name));
                        hkbInternal_lua_concat(s, 2);
                    }
                    else if (type == 0)
                        pushstring(s, "object");
                    else
                        pushstring(s, hkbInternal_hks_s_compilerTypeName_2[type]);
                    hkbInternal_hks_obj_settable(s, s->m_base + 1, s->m_top - 2, s->m_top - 1);
                    s->m_top -= 2;
                }
            }

            removeAt(s, -(int)(s->m_top - s->m_base));
            return 1;
        }
    }
}
}   // namespace ns_hkbInternal_hks_struct_describe

// @f4 0x141a41bd0
namespace ns_hkbInternal_hks_struct_create {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
namespace hks {
struct InternString
{
    uint8_t pad0[0x14];
    char m_data[1];
};
}

struct HksObject
{
    unsigned int t;
    hks::InternString* v; // HksValue
};

namespace hks {
struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State
{
    uint8_t pad0[0x48];
    hks::ApiStack m_apistack;
};
}

void* hkbInternal_hksi_hks_createstruct(hkbInternal::lua_State*, void*);
void* hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_hkbInternal_hks_InternString(hkbInternal::lua_State*, hkbInternal::hks::InternString*);
void* hkbInternal_luaL_checklstring(hkbInternal::lua_State*, int, unsigned __int64*);
int hkbInternal_luaL_error(hkbInternal::lua_State*, const char*, ...);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a41bd0
int struct_create(lua_State* s)
{
    hkbInternal_luaL_checklstring(s, 1, 0);
    void* proto = hkbInternal_hks_StructUtil_findProto_hkbInternal_lua_State_hkbInternal_hks_InternString(s, s->m_apistack.base->v);
    if (proto == 0)
    {
        return hkbInternal_luaL_error(s, "Structure '%s' is not defined.", s->m_apistack.base->v->m_data);
    }
    hkbInternal_hksi_hks_createstruct(s, proto);
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_struct_create

// @f4 0x141a41c40
namespace ns_hkbInternal_hks_table_concat {
namespace hkbInternal {

struct HksObject {
    int type;
    char pad[0xc];
};

struct lua_State {
    char pad[0x48];
    HksObject* top;
    HksObject* base;
};

struct luaL_Buffer {
    char storage[0x220];
};

void hksL_checktable(lua_State*, int);
const char* luaL_optlstring(lua_State*, int, const char*, size_t*);
int luaL_optinteger(lua_State*, int, int);
size_t hks_obj_objlen(lua_State*, const HksObject*);
void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);
void luaL_buffinit(lua_State*, luaL_Buffer*);
void luaL_addlstring(luaL_Buffer*, const char*, size_t);

extern "C" {
void hkbInternal_luaL_addvalue(luaL_Buffer*);
void hkbInternal_luaL_pushresult(luaL_Buffer*);
}

namespace hks {

// src: PC_PDB_2019 0x141a41c40
int table_concat(lua_State* s)
{
    hksL_checktable(s, 1);
    size_t len = 0;
    const char* sep = luaL_optlstring(s, 2, "", &len);
    int b = luaL_optinteger(s, 3, 1);
    size_t n = 0;
    if (s->base < s->top)
        n = hks_obj_objlen(s, s->base);
    int e = luaL_optinteger(s, 4, (int)n);
    luaL_Buffer buf;
    luaL_buffinit(s, &buf);
    if (b <= e) {
        size_t seplen = len;
        for (; b <= e; ++b) {
            HksObject* top = s->top;
            hks_obj_rawgeti(s, s->base, b, top);
            s->top = top + 1;
            hkbInternal_luaL_addvalue(&buf);
            if (b < e)
                luaL_addlstring(&buf, sep, seplen);
        }
    }
    hkbInternal_luaL_pushresult(&buf);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_table_concat

// @f4 0x141a41d60
namespace ns_hkbInternal_hks_table_foreach {
// Havok Script (hks) table library: foreach, as Lua 5.1's ltablib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            float n;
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
        LUA_TNUMBER = 3,
        LUA_TTABLE = 5,
        LUA_TFUNCTION = 6
    };

    void lua_call(lua_State* L, int nargs, int nresults);
    void hks_obj_next(lua_State* L, const HksObject* t, HksObject* key, HksObject* value);

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline void hksi_lua_pushnil(lua_State* L)
    {
        HksObject* top = L->m_top;
        top++->t = LUA_TNIL;
        L->m_top = top;
    }

    // the next key/value pair of the table at stack slot 1 after the key on top
    __forceinline int hksi_lua_next1(lua_State* L)
    {
        HksObject* top = L->m_top;
        hks_obj_next(L, L->m_base, top - 1, top);
        L->m_top = top + 1;
        if ((top[-1].t & 0xf) == LUA_TNIL)
        {
            L->m_top -= 2;
            return 0;
        }
        return 1;
    }


    __forceinline void hksi_lua_pushvalue_pos(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        HksObject* top = L->m_top;
        *top = *o;
        L->m_top = top + 1;
    }

    __forceinline void hksi_lua_pushvalue_neg(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }
}

void hkbInternal_luaL_checktype(hkbInternal::lua_State* L, int narg, int t);   // hkbInternal::luaL_checktype

// src: PC_PDB_2019 0x141a41d60
int hkbInternal_hks_table_foreach(hkbInternal::lua_State* L)   // foreach
{
    using namespace hkbInternal;
    hkbInternal_luaL_checktype(L, 1, LUA_TTABLE);
    hkbInternal_luaL_checktype(L, 2, LUA_TFUNCTION);
    hksi_lua_settop(L, 2);
    hksi_lua_pushnil(L);   // first key
    while (hksi_lua_next1(L))
    {
        hksi_lua_pushvalue_pos(L, 2);
        hksi_lua_pushvalue_neg(L, -3);   // key
        hksi_lua_pushvalue_neg(L, -3);   // value
        lua_call(L, 2, 1);
        const HksObject* r = L->m_top - 1;
        if (!(r >= L->m_base && (r->t & 0xf) == LUA_TNIL))
            return 1;
        L->m_top -= 2;   // remove value and result
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_table_foreach

// @f4 0x141a41e90
namespace ns_hkbInternal_hks_table_foreachi {
namespace hkbInternal {

// A script value: its type tag in the low four bits, then the value.
struct HksObject {
    uint32_t t;
    union {
        float n;
        void* p;
    } v;
};

enum { LUA_TNIL = 0, LUA_TNUMBER = 3, LUA_TTABLE = 5, LUA_TIFUNCTION = 6 };

struct lua_State {
    uint8_t stateData[0x48];
    HksObject* top;
    HksObject* base;
};

void hkbInternal_luaL_checktype(lua_State* L, int narg, int t);  // luaL_checktype
size_t hks_obj_objlen(lua_State* L, const HksObject* o);
void hks_obj_rawgeti(lua_State* L, const HksObject* t, int n, HksObject* res);
void lua_call(lua_State* L, int nargs, int nresults);  // lua_call

namespace hks {

// The stack slot of a positive index.
inline HksObject* index2adr(lua_State* L, int idx) { return L->base + (idx - 1); }

// Sets the stack top to a negative index (the index's slot becomes the new top).
inline void settop(lua_State* L, int idx) { L->top += idx + 1; }

inline void pushvalue(lua_State* L, int idx)
{
    HksObject* top = L->top;
    *top = *index2adr(L, idx);
    L->top = top + 1;
}

inline void pushnumber(lua_State* L, float n)
{
    HksObject* top = L->top;
    top->t = LUA_TNUMBER;
    top->v.n = n;
    L->top = top + 1;
}

inline void rawgeti(lua_State* L, int idx, int n)
{
    HksObject* top = L->top;
    hks_obj_rawgeti(L, index2adr(L, idx), n, top);
    L->top = top + 1;
}

int table_foreachi(lua_State* L);

// table.foreachi: calls the function with each index and value of the array part until it returns a non-nil value.
// src: PC_PDB_2019 0x141a41e90
int table_foreachi(lua_State* L)
{
    hkbInternal_luaL_checktype(L, 1, LUA_TTABLE);
    hkbInternal_luaL_checktype(L, 2, LUA_TIFUNCTION);
    HksObject* newTop = L->base + 2;
    for (HksObject* o = L->top; o < newTop; ++o)
        o->t = LUA_TNIL;
    L->top = newTop;
    int n = 0;
    if (L->base < newTop)
        n = static_cast<int>(hks_obj_objlen(L, L->base));
    for (int i = 1; i <= n; ++i) {
        pushvalue(L, 2);
        pushnumber(L, static_cast<float>(i));
        rawgeti(L, 1, i);
        lua_call(L, 2, 1);
        HksObject* result = L->top - 1;
        if (result < L->base || (result->t & 0xf) != LUA_TNIL)
            return 1;
        settop(L, -2);
    }
    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_table_foreachi

// @f4 0x141a41fb0
namespace ns_hkbInternal_hks_table_insert {
// src: PC_PDB_2019 0x141a41fb0 hkbInternal::hks::table_insert
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
void hksL_checktable(lua_State* s, int narg);
unsigned long long hks_obj_objlen(lua_State* s, const HksObject* o);
void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* out);
void hks_obj_rawseti(lua_State* s, const HksObject* t, int n, const HksObject* v);
int luaL_checkinteger(lua_State* s, int narg);
int luaL_error(lua_State* s, const char* fmt, ...);
namespace hks {
int table_insert(lua_State* s)
{
  int nargs = (int)(s->m_top - s->m_base);
  hksL_checktable(s, 1);
  int n;
  if (s->m_base >= s->m_top)
    n = 0;
  else
    n = (int)hks_obj_objlen(s, s->m_base);
  int pos;
  if (nargs == 2) {
    pos = n + 1;
  } else if (nargs > 2) {
    pos = luaL_checkinteger(s, 2);
    HksObject* newTop = s->m_base + 3;
    for (HksObject* p = s->m_top; p < newTop; p++) p->t = 0;
    s->m_top = newTop;
  } else {
    return luaL_error(s, "inserted value must be specified");
  }
  for (int i = n; i >= pos; i--) {
    HksObject* top = s->m_top;
    hks_obj_rawgeti(s, s->m_base, i, top);
    s->m_top = top + 1;
    hks_obj_rawseti(s, s->m_base, i + 1, s->m_top - 1);
    s->m_top--;
  }
  hks_obj_rawseti(s, s->m_base, pos, s->m_top - 1);
  s->m_top--;
  return 0;
}
}
}
}   // namespace ns_hkbInternal_hks_table_insert

// @f4 0x141a420e0
namespace ns_hkbInternal_hks_table_create {
void hkbInternal_lua_createtable(void*, int, int);
int hkbInternal_luaL_checkinteger(void*, int);

int hkbInternal_hks_table_create(void* apArg1)
{
    int result = hkbInternal_luaL_checkinteger(apArg1, 1);
    int result2 = hkbInternal_luaL_checkinteger(apArg1, 2);
    hkbInternal_lua_createtable(apArg1, result, result2);
    return 1;
}
}   // namespace ns_hkbInternal_hks_table_create

// @f4 0x141a42130
namespace ns_hkbInternal_hks_table_getn {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct lua_State;
struct HksObject;

struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
    StackValue* object;
};

struct HksObject
{
    uint8_t unknown000[1];
};

void hksL_checktable(lua_State* state, int index);

uint64_t hks_obj_objlen(lua_State* state, const HksObject* object);

}

int hkbInternal_hks_table_getn(hkbInternal::lua_State* state)
{
    hkbInternal::hksL_checktable(state, 1);
    uint64_t length = (state->object >= state->stack)
        ? 0
        : hkbInternal::hks_obj_objlen(state, (const hkbInternal::HksObject*)state->object);
    hkbInternal::StackValue* slot = state->stack;
    slot->type = 3;
    slot->number = (float)(int)length;
    state->stack = slot + 1;
    return 1;
}
}   // namespace ns_hkbInternal_hks_table_getn

// @f4 0x141a42190
namespace ns_hkbInternal_hks_table_remove {
void hkbInternal_hks_obj_rawgeti(__int64, __int64, int, __int64);
void hkbInternal_hks_obj_rawseti(__int64, __int64, int, __int64);
__int64 hkbInternal_hks_obj_objlen(__int64, __int64);
int hkbInternal_luaL_optinteger(__int64, int, int);
void hkbInternal_hksL_checktable(__int64, int);

int hkbInternal_hks_table_remove(__int64 obj)
{
    __int64 value2;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    unsigned int value9;
    __int64 value10;
    __int64 value11;
    __int64 ptr;
    unsigned int value12;
    __int64 value13;
    __int64 value14;
    hkbInternal_hksL_checktable(obj, 1);
    __int64 value = *(__int64*)((char*)obj + 0x50);
    if ((unsigned __int64)value >= (unsigned __int64)*(__int64*)((char*)obj + 0x48)) {
        value2 = 0;
    } else {
        value2 = hkbInternal_hks_obj_objlen(obj, value);
    }
    unsigned int value3 = hkbInternal_luaL_optinteger(obj, 2, (unsigned int)value2);
    unsigned int value4 = value3;
    if ((int)value3 >= 1) {
        if ((int)value3 <= (int)(unsigned int)value2) {
            value5 = *(__int64*)((char*)obj + 0x50);
            value6 = *(__int64*)((char*)obj + 0x48);
            hkbInternal_hks_obj_rawgeti(obj, value5, value3, value6);
            *(__int64*)((char*)obj + 0x48) = value6 + 16;
            if ((int)value4 < (int)(unsigned int)value2) {
                do {
                    value7 = *(__int64*)((char*)obj + 0x48);
                    value8 = *(__int64*)((char*)obj + 0x50);
                    value9 = value4 + 1;
                    hkbInternal_hks_obj_rawgeti(obj, value8, value9, value7);
                    value10 = *(__int64*)((char*)obj + 0x50);
                    value11 = value7 + 16;
                    *(__int64*)((char*)obj + 0x48) = value11;
                    hkbInternal_hks_obj_rawseti(obj, value10, value4, value11 + -16);
                    *(__int64*)((char*)obj + 0x48) += (__int64)-16;
                    value4 = value9;
                } while ((int)value9 < (int)(unsigned int)value2);
            }
            ptr = *(__int64*)((char*)obj + 0x48);
            value12 = (unsigned int)value2;
            value13 = ptr + 16;
            *(int*)ptr = 0;
            value14 = *(__int64*)((char*)obj + 0x50);
            *(__int64*)((char*)obj + 0x48) = value13;
            hkbInternal_hks_obj_rawseti(obj, value14, value12, value13 + -16);
            *(__int64*)((char*)obj + 0x48) += (__int64)-16;
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_table_remove

// @f4 0x141a422d0
namespace ns_hkbInternal_hks_table_maxn {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    uint64_t bits;
    float number;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uint64_t uiUnknown00;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct HksGlobal;

struct CallStack
{
    struct ActivationRecord;
    ActivationRecord* uiUnknown00;
    ActivationRecord* uiUnknown08;
    ActivationRecord* uiUnknown10;
    const hksInstruction* uiUnknown18;
    const hksInstruction* uiUnknown20;
    int uiUnknown28;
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

void hksL_checktable(lua_State* s, int index);
void hks_obj_next(lua_State* s, const HksObject* table, HksObject* key, HksObject* value);
float hks_obj_tonumber(lua_State* s, const HksObject* object);

inline int lua_nextT(lua_State* s, int idx)
{
    const HksObject* table = s->m_apistack.base + (idx - 1);
    HksObject* key = s->m_apistack.top - 1;
    HksObject* value = key + 1;
    hks_obj_next(s, table, key, value);
    s->m_apistack.top = value + 1;
    if ((key->t & 0xf) == 0)
    {
        s->m_apistack.top -= 2;
        return 0;
    }
    return 1;
}

inline void lua_popT(lua_State* s, int n)
{
    s->m_apistack.top -= n;
}

inline float lua_tonumberT(lua_State* s, int idx)
{
    const HksObject* o = s->m_apistack.top + idx;
    if (o < s->m_apistack.base)
        return 0.0f;
    return hks_obj_tonumber(s, o);
}

inline void lua_settopT(lua_State* s, int index)
{
    if (index >= 0)
    {
        HksObject* top = s->m_apistack.top;
        HksObject* end = s->m_apistack.base + index;
        for (; top < end; ++top)
            top->t = 0;
        s->m_apistack.top = end;
    }
    else
        s->m_apistack.top += index + 1;
}

inline void lua_pushnilT(lua_State* s)
{
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    s->m_apistack.top = top + 1;
}

inline void lua_pushnumberT(lua_State* s, float n)
{
    HksObject* top = s->m_apistack.top;
    top->t = 3;
    top->v.number = n;
    s->m_apistack.top = top + 1;
}

namespace hks
{
// src: PC_PDB_2019 0x141a422d0
int table_maxn(lua_State* s)
{
    float maximum = 0.0f;
    hksL_checktable(s, 1);
    lua_settopT(s, 1);
    lua_pushnilT(s);
    while (lua_nextT(s, 1))
    {
        const HksObject* value = s->m_apistack.top - 1;
        lua_popT(s, 1);
        const HksObject* base = s->m_apistack.base;
        const HksObject* key = value - 1;
        if ((key < base ? 0 : (key->t & 0xf)) != 3)
            continue;
        const float index = lua_tonumberT(s, -1);
        if (index > maximum)
            maximum = index;
    }
    lua_settopT(s, 0);
    lua_pushnumberT(s, maximum);
    return 1;
}
}
}
}   // namespace ns_hkbInternal_hks_table_maxn

// @f4 0x141a423f0
namespace ns_hkbInternal_hks_swap {
extern void hkbInternal_hks_obj_rawseti(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_swap(int64_t argument1,uint32_t argument2,uint32_t argument3)
{
  hkbInternal_hks_obj_rawseti((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x50)), (uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x48) + -0x10));
  *(int64_t *)(argument1 + 0x48) = *(int64_t *)(argument1 + 0x48) + -0x10;
  hkbInternal_hks_obj_rawseti((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x50)), (uint64_t)(argument3), (uint64_t)(*(int64_t *)(argument1 + 0x48) + -0x10));
  *(int64_t *)(argument1 + 0x48) = *(int64_t *)(argument1 + 0x48) + -0x10;
  return;
}
}   // namespace ns_hkbInternal_hks_swap

// @f4 0x141a42450
namespace ns_hkbInternal_hks_lessthan {
// Havok Script (hks) table library: sort_comp, as Lua 5.1's ltablib.c, with the hks stack inlines.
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
        LUA_TBOOLEAN = 1
    };

    int hksi_lua_lessthan(lua_State* L, int index1, int index2);
    void hksi_lua_pushvalue(lua_State* L, int idx);
    void lua_call(lua_State* L, int nargs, int nresults);

    // the function argument (stack slot 2)
    __forceinline void hks_pushsortfunction(lua_State* L)
    {
        const HksObject* fn = L->m_base + 1;
        HksObject* top = L->m_top;
        *top = *fn;
        L->m_top = top + 1;
    }

    // move the top value down to slot -3
    __forceinline void hks_insert3(lua_State* L)
    {
        HksObject* __restrict top = L->m_top;
        HksObject c = *(top + (-1));
        top[-1] = top[-2];
        top[-2] = top[-3];
        top[-3] = c;
        L->m_top = top;
    }

    __forceinline int hksi_lua_toboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_top + idx;
        if (o < L->m_base)
            return 0;
        int t = o->t & 0xf;
        return !(t == LUA_TNIL || (t == LUA_TBOOLEAN && o->b == 0));
    }
}

// src: PC_PDB_2019 0x141a42450
int hkbInternal_hks_lessthan(hkbInternal::lua_State* L, int a, int b, int noFunction)   // sort_comp
{
    using namespace hkbInternal;
    if (noFunction)   // no function? use the standard comparison
        return hksi_lua_lessthan(L, a, b);
    hksi_lua_pushvalue(L, a);
    if (b < 0)
        --b;
    hksi_lua_pushvalue(L, b);
    hks_pushsortfunction(L);
    hks_insert3(L);
    lua_call(L, 2, 1);
    int res = hksi_lua_toboolean(L, -1);
    L->m_top -= 1;
    return res;
}
}   // namespace ns_hkbInternal_hks_lessthan

// @f4 0x141a42530
namespace ns_hkbInternal_hks_quicksort {
namespace hkbInternal {
union HksValue {
  void *ptr;
  float number;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
struct lua_State;
extern void hks_obj_rawgeti(lua_State *, const HksObject *, int, HksObject *);
struct lua_State {
  char callState[72];
  struct ApiStack {
    HksObject *top, *base;
  } m_apistack;
  void get(int index) {
    HksObject *top = m_apistack.top;
    hks_obj_rawgeti(this, m_apistack.base, index, top);
    m_apistack.top = top + 1;
  }
  void removeSecond() {
    HksObject *top = m_apistack.top;
    HksObject *src = top - 1;
    HksObject *dst = src - 1;
    for (int i = 0; i < 2; ++i)
      *dst++ = *src++;
    m_apistack.top = top - 1;
  }
};
namespace hks {
extern int hkbInternal_hks_lessthan(lua_State *, int, int, int);
extern void hkbInternal_hks_swap(lua_State *, int, int);
// src: PC_PDB_2019 0x141a42530
void quicksort(lua_State *s, int l, int r, int flag) {
  if (l >= r)
    return;
  s->get(l);
  s->get(r);
  if (hkbInternal_hks_lessthan(s, -1, -2, flag))
    hkbInternal_hks_swap(s, l, r);
  else
    s->m_apistack.top -= 2;
  if (r - l == 1)
    return;
  int mid = (l + r) / 2;
  s->get(l);
  s->get(mid);
  if (hkbInternal_hks_lessthan(s, -2, -1, flag)) {
    s->removeSecond();
    s->get(r);
    if (hkbInternal_hks_lessthan(s, -2, -1, flag))
      s->m_apistack.top -= 2;
    else
      hkbInternal_hks_swap(s, mid, r);
  } else
    hkbInternal_hks_swap(s, l, mid);
  if (r - l == 2)
    return;
  s->get(mid);
  int i = l + 1, j = r - 1;
  while (i <= j) {
    s->get(i);
    while (hkbInternal_hks_lessthan(s, -1, -2, flag)) {
      --s->m_apistack.top;
      s->get(++i);
    }
    s->get(j);
    while (hkbInternal_hks_lessthan(s, -3, -1, flag)) {
      --s->m_apistack.top;
      s->get(--j);
    }
    if (i <= j) {
      if (i != j)
        hkbInternal_hks_swap(s, i, j);
      else
        s->m_apistack.top -= 2;
      ++i;
      --j;
    } else
      s->m_apistack.top -= 2;
  }
  --s->m_apistack.top;
  quicksort(s, l, j, flag);
  quicksort(s, i, r, flag);
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_quicksort

// @f4 0x141a42890
namespace ns_hkbInternal_hks_table_sort {
// Havok Script (hks) table library: sort, as Lua 5.1's ltablib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNONE = -1,
        LUA_TNIL = 0,
        LUA_TFUNCTION = 6,
        LUA_TIFUNCTION = 9,
        LUA_TCFUNCTION = 10
    };

    namespace hks
    {
        void quicksort(lua_State* L, int lo, int up, int noFunction);
    }

    void hksL_checktable(lua_State* L, int narg);
    size_t hks_obj_objlen(lua_State* L, const HksObject* o);
    void luaL_argcheck(lua_State* L, int cond, int narg, const char* extramsg);

    // a positive index's slot, or null past the top
    __forceinline const HksObject* hks_argslot(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        return o < L->m_top ? o : 0;
    }

    __forceinline size_t hksi_lua_objlen(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        return hks_obj_objlen(L, o);
    }

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline int hksi_lua_isnil(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        return (o->t & 0xf) == LUA_TNIL;
    }

    __forceinline int hksi_lua_type(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return LUA_TNONE;
        int t = o->t & 0xf;
        if (t == LUA_TIFUNCTION || t == LUA_TCFUNCTION)
            return LUA_TFUNCTION;
        return t;
    }
}

extern const char string_1844[];   // "function expected"

// src: PC_PDB_2019 0x141a42890
int hkbInternal_hks_table_sort(hkbInternal::lua_State* L)   // sort
{
    using namespace hkbInternal;
    hksL_checktable(L, 1);
    size_t n = hksi_lua_objlen(L, 1);
    if (n <= 1)   // only one element?
        return 0;
    hksi_lua_settop(L, 2);   // make sure there is two arguments
    const HksObject* f = L->m_base + 1;
    if (!(f < L->m_top && (f->t & 0xf) == LUA_TNIL))   // is there a 2nd argument?
        luaL_argcheck(L, hksi_lua_type(L, 2) == LUA_TFUNCTION, 2, string_1844);
    hks::quicksort(L, 1, (int)n, hksi_lua_isnil(L, 2));
    return 0;
}
}   // namespace ns_hkbInternal_hks_table_sort

// @f4 0x141a429b0
namespace ns_hkbInternal_hksi_bufferToStack {
struct lua_State;
struct HksObject;

extern "C" uint64_t hkbInternal_hks_obj_objlen(lua_State* state, const HksObject* obj);
extern "C" uint64_t hkbInternal_hksi_lua_objlen(lua_State* state, int index);
extern "C" void hkbInternal_hksi_lua_concat(lua_State* state, int count);
extern "C" void hkbInternal_hksi_lua_pushlstring(lua_State* state, const char* str, uint64_t len);

namespace hkbInternal
{
struct HksBuffer
{
    char* m0;
    int m8;
    uint8_t pad0c[4];
    lua_State* m10;
    char m18[1];
};

// src: PC_PDB_2019 0x141a429b0
void hksi_bufferToStack(HksBuffer* buffer)
{
    if (buffer->m8 > 1)
    {
        lua_State* state = buffer->m10;
        int index = 1;
        uint64_t total = 0;
        uint64_t top = (uint64_t)*(uint64_t*)((uint8_t*)state + 0x48) - 0x10;
        if (top < *(uint64_t*)((uint8_t*)state + 0x50))
            total = 0;
        else
            total = hkbInternal_hks_obj_objlen(state, (const HksObject*)top);
        int stackIndex = -2;
        while (true)
        {
            uint64_t partLen = hkbInternal_hksi_lua_objlen(state, stackIndex);
            int remaining = buffer->m8 - index + 1;
            if (remaining >= 10 || total > partLen)
            {
                total += partLen;
                ++index;
                --stackIndex;
                if (index >= buffer->m8)
                    break;
            }
            else
                break;
        }
        hkbInternal_hksi_lua_concat(state, index);
        buffer->m8 += 1 - index;
    }
    char* start = buffer->m0;
    uint64_t len = (uint64_t)start - (uint64_t)buffer - 0x18;
    hkbInternal_hksi_lua_pushlstring(buffer->m10, buffer->m18, len);
    ++buffer->m8;
    buffer->m0 = buffer->m18;
}
}
}   // namespace ns_hkbInternal_hksi_bufferToStack

// @f4 0x141a42a90
namespace ns_hkbInternal_getSourceOffset {
struct Stream;

int hkbInternal_hksf_fgetc(Stream*);
void hkbInternal_hksf_fseek(Stream*, int, int);

int hkbInternal_getSourceOffset(Stream* stream)
{
    int ch = hkbInternal_hksf_fgetc(stream);
    if (ch != 0x23)
    {
        hkbInternal_hksf_fseek(stream, 0, 0);
        return 0;
    }

    int count = 1;
    do
    {
        if (ch == -1)
            break;
        ++count;
        ch = (int8_t)hkbInternal_hksf_fgetc(stream);
    } while (ch != 0x0a);

    return count;
}
}   // namespace ns_hkbInternal_getSourceOffset

// @f4 0x141a42af0
namespace ns_hkbInternal_return_file_error {
namespace hkbInternal {

struct lua_State;

const char* lua_pushfstring(lua_State* L, const char* fmt, ...);

// src: PC_PDB_2019 0x141a42af0
int return_file_error(lua_State* s, const char* filename)
{
    char errormessage[80];
    strerror_s(errormessage, sizeof(errormessage), errno);
    lua_pushfstring(s, "cannot open %s: %s", filename, errormessage);
    return -5;
}

}
}   // namespace ns_hkbInternal_return_file_error

// @f4 0x141a42b50
namespace ns_hkbInternal_cleanFileName {
namespace hkbInternal { void cleanFileName(const char* instr, char* outstr); }

// src: PC_PDB_2019 0x141a42b50
void hkbInternal::cleanFileName(const char* instr, char* outstr)
{
    int count = 0;
    unsigned dots = 0;
    while (*instr)
    {
        if (++count == 0x103)
            break;
        char c = *instr;
        if (c == '.')
        {
            dots++;
        }
        else if (dots == 1 && (c == '/' || c == '\\'))
        {
            dots = 0;
        }
        else
        {
            if (dots)
            {
                for (unsigned i = 0; i < dots; i++)
                    *outstr++ = '.';
                dots = 0;
            }
            *outstr++ = *instr;
        }
        instr++;
    }
    *outstr = 0;
}
}   // namespace ns_hkbInternal_cleanFileName

// @f4 0x141a42bf0
namespace ns_hkbInternal_fileReader {
struct HksFile;

int hkbInternal_hksf_feof(HksFile* file);
size_t hkbInternal_hksf_fread(void* data, size_t elementSize, size_t count, HksFile* file);

struct HksFileReaderData
{
    uint32_t state;
    uint8_t pad04[4];
    HksFile* file;
    uint8_t buffer[0x800];
};

// src: PC_PDB_2019 0x141a42bf0
char* fileReader(HksFile* s, HksFileReaderData* data, size_t* size)
{
    if (data->state != 0)
    {
        uint8_t* text = (uint8_t*)data + 0x10;
        data->state = 0;
        text[0] = 0x0a;
        *(uint8_t*)((uint8_t*)data + 0x11) = 0;
        *size = 1;
        return (char*)text;
    }

    if (hkbInternal_hksf_feof(data->file) != 0)
        return 0;

    HksFile* file = data->file;
    uint8_t* buffer = (uint8_t*)data + 0x10;
    size_t result = hkbInternal_hksf_fread(buffer, 1, 0x800, file);
    *size = result;
    return result != 0 ? (char*)buffer : 0;
}
}   // namespace ns_hkbInternal_fileReader

// @f4 0x141a42c90
namespace ns_hkbInternal_bufferReader {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};


void* hkbInternal_bufferReader(void* apArg1, Object* apArg2, Object2* apArg3)
{
    if (apArg2->m8 == 0)
    {
        return 0;
    }
    apArg3->m0 = apArg2->m8;
    void* value = apArg2->m0;
    apArg2->m8 = 0;
    return value;
}
}   // namespace ns_hkbInternal_bufferReader

// @f4 0x141a42cb0
namespace ns_hkbInternal_getluaL_RegSize {
int hkbInternal_getluaL_RegSize(int64_t *argument1)
{
  int64_t value1;
  int value2;

  value2 = 0;
  value1 = *argument1;
  while (value1 != 0) {
    argument1 = argument1 + 2;
    value2 = value2 + 1;
    value1 = *argument1;
  }
  return value2;
}
}   // namespace ns_hkbInternal_getluaL_RegSize

// @f4 0x141a42ce0
namespace ns_hkbInternal_hksI_openlib {
namespace hkbInternal {
union HksValue { void *pointer; float number; };
struct HksObject { unsigned t; HksValue v; };
struct lua_State {
    char callState[72];
    struct ApiStack { HksObject *top, *base; } m_apistack;
    void removeSecond() {
        HksObject *top = m_apistack.top;
        for (int i = -2; i < 0; ++i)
            top[i] = top[i + 1];
        m_apistack.top = top - 1;
    }
};
typedef int (*lua_CFunction)(lua_State*);
struct luaL_Reg { const char *name; lua_CFunction func; };
const char* luaL_findtable(lua_State*, int, const char*, int);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
int luaL_error(lua_State*, const char*, ...);
void hksi_lua_setfield(lua_State*, int, const char*);
void hksi_lua_insert(lua_State*, int);
void hksi_lua_pushvalue(lua_State*, int);
int hkss_stringPrint(char*, size_t, const char*, ...);
void hks_pushcclosure(lua_State*, lua_CFunction, int, const char*, int, int);
}
using namespace hkbInternal;
extern int hkbInternal_getluaL_RegSize(const luaL_Reg* functions);
void hkbInternal_hksI_openlib(lua_State *s, const char *libname, const luaL_Reg *functions, int nup, int isHksFunc) {
    lua_State::ApiStack &stack = s->m_apistack;
    if (libname) {
        luaL_findtable(s, -10000, "_LOADED", 1);
        HksObject table = stack.top[-1];
        hksi_lua_pushlstring(s, libname, strlen(libname));
        HksObject field = hks_obj_getfield(s, table, stack.top[-1]);
        HksObject *out = stack.top;
        stack.top = out - 1;
        out--;
        *out++ = field;
        stack.top = out;
        HksObject *top = stack.top - 1;
        if (top < stack.base || ((top->t & 15) != 5 && (top->t & 15) != 12)) {
            --stack.top;
            if (luaL_findtable(s, -10002, libname, hkbInternal_getluaL_RegSize(functions)))
                luaL_error(s, "name conflict for module '%s'", libname);
            HksObject *dest = stack.top;
            *dest = dest[-1];
            stack.top = dest + 1;
            hksi_lua_setfield(s, -3, libname);
        }
        s->removeSecond();
        hksi_lua_insert(s, -(nup + 1));
    }
    const char *name;
    for (; (name = functions->name) != 0; ++functions) {
        for (int i = 0; i < nup; ++i)
            hksi_lua_pushvalue(s, -nup);
        char fullName[512];
        if (libname) {
            hkss_stringPrint(fullName, sizeof(fullName), "%s.%s", libname, functions->name);
            name = fullName;
        }
        hks_pushcclosure(s, functions->func, nup, name, isHksFunc, 0);
        hksi_lua_setfield(s, -(nup + 2), functions->name);
    }
    stack.top -= nup;
}
}   // namespace ns_hkbInternal_hksI_openlib

// @f4 0x141a42f50
namespace ns_hkbInternal_hksDefaultLogger {
// Same code as 0x141b15ec0 (matched). Original name unknown.

void hkbInternal_hksDefaultLogger(void* context, const char* format, ...)
{
}
}   // namespace ns_hkbInternal_hksDefaultLogger

// @f4 0x141a42f70
namespace ns_hkbInternal_init_state_common {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkbInternal_hks_CallStack_init(void*, void*, void*);
void hkbInternal_hks_CallStack_initApiStack(void*, void*, void*);

void hkbInternal_init_state_common(void* apArg1, Object* apArg2)
{
    hkbInternal_hks_CallStack_initApiStack(&apArg2->m18, apArg1, apArg2);
    hkbInternal_hks_CallStack_init(&apArg2->m18, apArg1, apArg2);
}
}   // namespace ns_hkbInternal_init_state_common

// @f4 0x141a42fc0
namespace ns_hkbInternal_hksDefaultPanic {
namespace hkbInternal
{
struct lua_State;

struct HksObject
{
    unsigned int t;
    void* v;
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
    int linedefined;
    int lastlinedefined;
    void* reserved;
    char short_src[512];
    void* reserved2[2];
};

typedef void (*PrintFunction)(lua_State* s, const char* format, ...);

struct global_State
{
    char reserved0[0x200];
    lua_State* mainThread;
    char reserved1[0x390];
    PrintFunction debugPrint;
};

struct lua_State
{
    void* header[2];
    global_State* globalState;
    void* reserved[6];
    HksObject* top;
    HksObject* base;
};

const char* hks_obj_tolstring(lua_State* s, HksObject* o, unsigned __int64* len);
const char* hks_getname(lua_State* s);
const char* lua_getlocal(lua_State* s, lua_Debug* ar, int n);
void hksL_tostring(lua_State* s, int index);

int hksDefaultPanic(lua_State* s);
}

using namespace hkbInternal;

int hkbInternal_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hkbInternal_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

extern const char string_1851[];
extern const char string_1852[];
extern const char string_1853[];
extern const char string_1854[];
extern const char string_1855[];

namespace
{
inline const char* ToString(lua_State* s, int index)
{
    HksObject* o = s->top + index;
    if (o < s->base)
        return 0;
    return hks_obj_tolstring(s, o, 0);
}
}

// src: PC_PDB_2019 0x141a42fc0
int hkbInternal::hksDefaultPanic(lua_State* s)
{
    const char* message = ToString(s, -1);
    PrintFunction print = s->globalState->debugPrint;
    lua_State* mainThread = s->globalState->mainThread;
    print(s, string_1851, hks_getname(mainThread), hks_getname(mainThread));
    print(s, string_1852, message);
    print(s, string_1853);

    lua_Debug record;
    for (int level = 1; hkbInternal_lua_getstack(s, level, &record); ++level)
    {
        if (!record.name)
            record.name = "?";
        hkbInternal_lua_getinfo(s, "Snlu", &record);
        print(s, string_1854, record.name, record.short_src, record.currentline);

        int index = 1;
        const char* localName = lua_getlocal(s, &record, index);
        while (localName)
        {
            hksL_tostring(s, -1);
            print(s, string_1855, index, localName, ToString(s, -1));
            --s->top;
            ++index;
            localName = lua_getlocal(s, &record, index);
        }
    }

    __debugbreak();
    return 0;
}
}   // namespace ns_hkbInternal_hksDefaultPanic

// @f4 0x141a43180
namespace ns_hkbInternal_hks_identity_map {
// Same code as 0x1428ca780 (matched). Original name unknown.

int hkbInternal_hks_identity_map(int handle, int value)
{
    (void)handle;
    return value;
}
}   // namespace ns_hkbInternal_hks_identity_map

// @f4 0x141a43190
namespace ns_hkbInternal_gcDisabledPolicy {
// Same code as 0x142302720 (matched). Original name unknown.
int hkbInternal_gcDisabledPolicy(void* self) { return 1; }
}   // namespace ns_hkbInternal_gcDisabledPolicy

// @f4 0x141a431e0
namespace ns_hkbInternal_stackObjectToString {
// src: PC_PDB_2019 0x141a431e0
namespace hkbInternal {
struct lua_State;
namespace hks {
class InternString;
// Jenkins lookup3 (big-endian byte order) over at most the first 31 characters
__forceinline unsigned int stringHash(char const* str, unsigned __int64 length)
{
    unsigned __int64 n = length < 31 ? length : 31;
    unsigned int a, b, c;
    a = b = c = (unsigned int)length + 0x6b6f7265u;
    if (n > 12) {
        a += *(const unsigned int*)(str);
        b += *(const unsigned int*)(str + 4);
        c += *(const unsigned int*)(str + 8);
        a -= c; a ^= _rotl(c, 4);  c += b;
        b -= a; b ^= _rotl(a, 6);  a += c;
        c -= b; c ^= _rotl(b, 8);  b += a;
        a -= c; a ^= _rotl(c, 16); c += b;
        b -= a; b ^= _rotr(a, 13); a += c;
        c -= b; c ^= _rotl(b, 4);  b += a;
        n -= 12; str += 12;
    }
    if (n > 12) {
        a += *(const unsigned int*)(str);
        b += *(const unsigned int*)(str + 4);
        c += *(const unsigned int*)(str + 8);
        a -= c; a ^= _rotl(c, 4);  c += b;
        b -= a; b ^= _rotl(a, 6);  a += c;
        c -= b; c ^= _rotl(b, 8);  b += a;
        a -= c; a ^= _rotl(c, 16); c += b;
        b -= a; b ^= _rotr(a, 13); a += c;
        c -= b; c ^= _rotl(b, 4);  b += a;
        n -= 12; str += 12;
    }
    switch (n) {
    case 12: c += *(const unsigned int*)(str + 8); b += *(const unsigned int*)(str + 4); a += *(const unsigned int*)(str); break;
    case 11: c += (unsigned int)(unsigned char)str[10] << 8;
    case 10: c += (unsigned int)(unsigned char)str[9] << 16;
    case 9:  c += (unsigned int)(unsigned char)str[8] << 24;
    case 8:  b += *(const unsigned int*)(str + 4); a += *(const unsigned int*)(str); break;
    case 7:  b += (unsigned int)(unsigned char)str[6] << 8;
    case 6:  b += (unsigned int)(unsigned char)str[5] << 16;
    case 5:  b += (unsigned int)(unsigned char)str[4] << 24;
    case 4:  a += *(const unsigned int*)(str); break;
    case 3:  a += (unsigned int)(unsigned char)str[2] << 8;
    case 2:  a += (unsigned int)(unsigned char)str[1] << 16;
    case 1:  a += (unsigned int)(unsigned char)str[0] << 24; break;
    case 0:  return c;
    }
    c ^= b; c -= _rotl(b, 14);
    a ^= c; a -= _rotl(c, 11);
    b ^= a; b -= _rotr(a, 7);
    c ^= b; c -= _rotl(b, 16);
    a ^= c; a -= _rotl(c, 4);
    b ^= a; b -= _rotl(a, 14);
    c ^= b; c -= _rotr(b, 8);
    return c;
}

class StringTable {
public:
    InternString* internHashed(lua_State* s, char const* str, unsigned __int64 length, unsigned int hash);
    __forceinline InternString* intern(lua_State* s, char const* str, unsigned __int64 length)
    {
        return internHashed(s, str, length, stringHash(str, length));
    }
};
}
struct HksGlobal {
    char m_unknown000[0x1a8];
    hks::StringTable m_stringTable;  // 0x1a8
};
struct lua_State {
    void* m_unknown00;
    void* m_unknown08;
    HksGlobal* m_global;  // 0x10
};
struct HksObject {
    unsigned int t;  // low 4 bits: type tag
    union {
        float number;
        hks::InternString* str;
    } v;
};
int hkss_stringPrint(char* buffer, unsigned __int64 size, char const* format, ...);


hks::InternString* stackObjectToString(lua_State* s, HksObject* src)
{
    if ((src->t & 0xf) == 3) {
        char buff[0x100];
        unsigned __int64 length = hkss_stringPrint(buff, sizeof(buff), "%0.8g", (double)src->v.number);
        hks::StringTable& table = s->m_global->m_stringTable;
        src->v.str = table.intern(s, buff, length);
        src->t = 4;
    }
    return (src->t & 0xf) == 4 ? src->v.str : 0;
}
}
}   // namespace ns_hkbInternal_stackObjectToString

// @f4 0x141a434d0
namespace ns_hkbInternal_concatenateStrings {
// src: PC_PDB_2019 (Havok Script internals). Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class InternString
        {
        public:
            void* m_next;                         // 00
            unsigned __int64 m_lengthbits;        // 08
            unsigned int m_hash;                  // 10
            char m_data[1];                       // 14

            unsigned __int64 getLength() const { return m_lengthbits & 0x3FFFFFFFFFFFFFFFull; }
            static InternString* getStringMemory(lua_State* s, unsigned __int64 length);
        };

        enum AllocTypes
        {
            HKS_ALLOC_STRING = 0x1c
        };

        class MemoryManager
        {
        public:
            void release(void* p, unsigned __int64 size, AllocTypes type);
        };

        class StringTable
        {
        public:
            InternString* intern_inplace(lua_State* s, InternString* str, unsigned __int64 length);
        };
    }

    struct HksObject
    {
        unsigned int t;                           // 00
        union
        {
            void* ptr;
            hks::InternString* str;
        } v;                                      // 08
    };

    struct HksGlobal
    {
        hks::MemoryManager m_memoryManager;       // 000
        char m_pad1[0x1a8 - 1];
        hks::StringTable m_stringTable;           // 1a8
    };

    struct ApiStack
    {
        HksObject* top;                           // 00
        HksObject* base;                          // 08
    };

    struct lua_State
    {
        void* m_header[2];                        // 00
        HksGlobal* m_global;                      // 10
        char m_pad18[0x48 - 0x18];
        ApiStack m_apistack;                      // 48
    };


}

hkbInternal::hks::InternString* hkbInternal_stackObjectToString(hkbInternal::lua_State* s, hkbInternal::HksObject* obj);

namespace hkbInternal
{
    inline HksObject* index2adr(lua_State* s, int idx)
    {
        if (idx > 0)
            return s->m_apistack.base + idx - 1;
        return s->m_apistack.top + idx;
    }

    // src: PC_PDB_2019 0x141a434d0
    int concatenateStrings(lua_State* s, int maxItems)
    {
        int i = 1;
        unsigned __int64 totalLength = 0;
        for (; i <= maxItems; ++i)
        {
            hks::InternString* str = hkbInternal_stackObjectToString(s, index2adr(s, -i));
            if (!str)
                break;
            totalLength += str->getLength();
        }
        int numItems = i - 1;
        HksObject* first = s->m_apistack.top - numItems;
        hks::InternString* result = hks::InternString::getStringMemory(s, totalLength);
        char* dest = result->m_data;
        for (HksObject* o = first; o < s->m_apistack.top; ++o)
        {
            hks::InternString* str = o->v.str;
            unsigned __int64 len = str->getLength();
            memcpy(dest, str->m_data, len);
            dest += len;
        }
        *dest = 0;
        hks::InternString* interned = s->m_global->m_stringTable.intern_inplace(s, result, totalLength);
        if (result != interned)
        {
            s->m_global->m_memoryManager.release(result, result->getLength() + 0x1b, hks::HKS_ALLOC_STRING);
            result = interned;
        }
        s->m_apistack.top = first + 1;
        first->v.str = result;
        first->t = 4;
        return numItems;
    }
}
}   // namespace ns_hkbInternal_concatenateStrings

// @f4 0x141a43650
namespace ns_hkLuaMemoryCallback {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    virtual void* vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkString_memCpy(void*, void*, int);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void* hkLuaMemoryCallback(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg3 == 0)
    {
        void* value4 = apArg3;
        if (apArg4 != 0)
        {
            Object* result = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
            void* result2 = result->m58->vf1((int)(__int64)apArg4);
            if (apArg2 != 0)
            {
                hkString_memCpy(result2, apArg2, 0);
            }
            value4 = result2;
        }
        return value4;
    }
    if (apArg2 != 0)
    {
        Object* result4 = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result4->m58->vf2(apArg2, (int)(__int64)apArg3);
    }
    return 0;
}
}   // namespace ns_hkLuaMemoryCallback

// @f4 0x141a43820
namespace ns_hkbInternal_hks_endianSwap_hkbInternal_hksInstruction {
extern void hkbInternal_hks_endianSwap(uint64_t, uint64_t);

uint32_t hkbInternal_hks_endianSwap_hkbInternal_hksInstruction(uint32_t argument1)
{

  hkbInternal_hks_endianSwap((uint64_t)(&argument1), (uint64_t)(4));
  return argument1;
}
}   // namespace ns_hkbInternal_hks_endianSwap_hkbInternal_hksInstruction

// @f4 0x141a43910
namespace ns_hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbInternal_LuaPlus_LuaObject_int {
namespace hkbInternal
{
    enum HksObjectType
    {
        HKS_TNIL = 0,
        HKS_TNUMBER = 3
    };

    // src: PC_PDB_2019 HksObject and HksObjectType, with the stack value layout.
    union HksValue
    {
        void* pointer;
        float number;
    };

    struct HksObject
    {
        HksObjectType type;
        HksValue value;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            ChunkHeader* next;
        };

        struct HksGlobal;
        struct ActivationRecord;
        struct hksInstruction;

        // src: reasoned from the call stack and API stack roles.
        struct CallStack
        {
            ActivationRecord* records;
            ActivationRecord* lastRecord;
            ActivationRecord* current;
            const hksInstruction* currentLuaPC;
            const hksInstruction* hookReturnAddress;
            int hookLevel;
        };

        struct ApiStack
        {
            HksObject* bottom;
            HksObject* top;
            HksObject* base;
        };
    }

    // src: PC_PDB_2019 lua_State, with the prefix through the API stack.
    struct lua_State
    {
        hks::ChunkHeader header;
        hks::HksGlobal* global;
        hks::CallStack callStack;
        hks::ApiStack apiStack;
    };

    // src: PC_PDB_2019 0x141a033d0
    int lua_pcall(lua_State* state, int arguments, int results, int errorHandler) throw(); // Q14: This API reports script errors through its status code.

    namespace LuaPlus
    {
        // src: reasoned from the state pointer used by LuaObject.
        class LuaState : public lua_State
        {
        public:
            void PushInteger(int value)
            {
                HksObject* slot = apiStack.top;
                slot->type = HKS_TNUMBER;
                slot->value.number = static_cast<float>(value);
                apiStack.top = slot + 1;
            }
        };

        // src: LuaPlus scoped stack restoration.
        class LuaAutoBlock
        {
        public:
            explicit LuaAutoBlock(LuaState* state)
                : m_state(state),
                  m_startTop(static_cast<int>(state->apiStack.top - state->apiStack.base))
            {
            }

            ~LuaAutoBlock()
            {
                if (m_startTop >= 0)
                {
                    HksObject* top = m_state->apiStack.top;
                    HksObject* restoredTop = m_state->apiStack.base + m_startTop;
                    while (top < restoredTop)
                        (top++)->type = HKS_TNIL;
                    m_state->apiStack.top = restoredTop;
                }
                else
                {
                    m_state->apiStack.top += m_startTop + 1;
                }
            }

        private:
            LuaState* m_state;
            int m_startTop;
        };

        // src: PC_PDB_2019 0x141a16be0
        void ReportError(lua_State* state) throw(); // Q14: Script errors follow the Lua error path.

        // src: PC_PDB_2019 LuaObject layout.
        class LuaObject
        {
        public:
            ~LuaObject(); // src: PC_PDB_2019 0x141a15c50

            // src: LuaPlus stack push operation.
            void PushStack(LuaState* state) const
            {
                HksObject* slot = state->apiStack.top;
                *slot = m_object;
                state->apiStack.top = slot + 1;
            }

            void PushStack() const
            {
                PushStack(m_state);
            }

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };

        template <class Result>
        class LuaFunction;

        template <>
        class LuaFunction<void>
        {
        public:
            template <class First, class Second>
            void operator()(First first, Second second);

        private:
            LuaObject m_functionObj;
        };

        // src: PC_PDB_2019 0x141a43910
        template <>
        void LuaFunction<void>::operator()<LuaObject, int>(LuaObject object, int number)
        {
            LuaState* state = m_functionObj.m_state;
            LuaAutoBlock autoBlock(state);

            m_functionObj.PushStack();
            object.PushStack(state);
            state->PushInteger(number);

            if (lua_pcall(state, 2, 0, 0))
                ReportError(state);
        }
    }
}
}   // namespace ns_hkbInternal_LuaPlus_LuaFunction_void_operator_call_hkbInternal_LuaPlus_LuaObject_int

// @f4 0x141a43d80
namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1 {
struct Vec4 {
    uint64_t x;
    uint64_t y;
    uint64_t z;
};

struct Allocator {
    uint8_t unk00[0x18];
    uint8_t unk18[0x30];
    uint8_t* cursor;
    uint8_t unk50[8];
    uint8_t* end;
};

struct Context {
    Allocator* allocator;
    Vec4 first;
    Vec4 second;
};

void hkbInternal_hks_CallStack_growApiStack(void* allocator, Allocator* state, uint32_t count);
void hkbInternal_hks_obj_rawget(Allocator* state, uint8_t* dest, uint8_t* src, uint8_t* src2);
void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState_int(void* target, Allocator* state, int flags);

void* hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1(Context* context, void* target, Vec4* source)
{
    Allocator* state = context->allocator;

    if ((uint8_t*)(state->cursor + 0x20) > state->end)
        hkbInternal_hks_CallStack_growApiStack((uint8_t*)state + 0x18, state, 2);

    uint8_t* cursor = state->cursor;
    *(uint64_t*)(cursor) = context->first.x;
    *(uint64_t*)(cursor + 8) = context->first.y;
    uint8_t* next = cursor + 0x10;
    state->cursor = next;
    *(uint64_t*)(next) = source->y;
    *(uint64_t*)(next + 8) = source->z;
    next += 0x10;
    state->cursor = next;

    uint8_t* src2 = next - 0x10;
    hkbInternal_hks_obj_rawget(state, next - 0x20, src2, src2);

    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState_int(target, context->allocator, -1);

    state->cursor -= 0x20;
    return target;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_hkbInternal_LuaPlus_LuaObject_1

// @f4 0x141a43f10
namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_char_1 {
// hkbInternal::LuaPlus::LuaObject::GetByType<const char*, 1>(const char* key) const
// src: PC_PDB_2019 0x141a43f10 (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// Raw-gets this[key] and returns it as a new LuaObject.

namespace hkbInternal
{
    struct lua_State;

    // src: Havok Script (object type tags)
    enum HksObjectType
    {
        TNIL = 0
    };

    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    void hks_obj_rawget(lua_State* s, const HksObject* t, const HksObject* key, HksObject* result);
    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks
{
    // src: Havok Script (CallStack)
    class CallStack
    {
    public:
        void growApiStack(lua_State* s, int size);

        void* m_records;           // 00
        void* m_lastrecord;        // 08
        void* m_current;           // 10
        void* m_current_lua_pc;    // 18
        void* m_hook_return_addr;  // 20
        int m_hook_level;          // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;            // 00
        HksObject* base;           // 08
        HksObject* alloc_top;      // 10
        HksObject* bottom;         // 18
    };
}

    // src: Havok Script (lua_State, reduced)
    struct lua_State
    {
        void* m_next;              // 00
        unsigned int m_flags;      // 08
        void* m_global;            // 10
        hks::CallStack m_callStack; // 18
        hks::ApiStack m_apistack;  // 48
    };

namespace LuaPlus
{
    class LuaState;

    class LuaObject
    {
    public:
        LuaObject(LuaState* state, int stackIndex);

        template <typename KeyT, int N>
        LuaObject GetByType(const KeyT key) const;

        LuaState* m_state;         // 00
        HksObject m_object;        // 08
        LuaObject* m_next;         // 18
        LuaObject* m_prev;         // 20
    };

    template <>
    LuaObject LuaObject::GetByType<const char*, 1>(const char* const key) const
    {
        lua_State* L = (lua_State*)m_state;
        if (L->m_apistack.top + 2 > L->m_apistack.alloc_top)
            L->m_callStack.growApiStack(L, 2);

        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;

        if (key == 0)
        {
            HksObject* nil = L->m_apistack.top;
            nil->t = TNIL;
            L->m_apistack.top = nil + 1;
        }
        else
        {
            hksi_lua_pushlstring(L, key, strlen(key));
        }

        hks_obj_rawget(L, L->m_apistack.top - 2, L->m_apistack.top - 1, L->m_apistack.top - 1);
        LuaObject ret(m_state, -1);
        L->m_apistack.top -= 2;
        return ret;
    }
}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetByType_char_1

// @f4 0x141a44300
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_int_hkbInternal_LPCD_LuaNil_0 {
namespace hkbInternal
{
    struct lua_State;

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

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44300
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const hkbInternal::LPCD::LuaNil&, 0>(int key, const hkbInternal::LPCD::LuaNil& value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_int_hkbInternal_LPCD_LuaNil_0

// @f4 0x141a443a0
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_int_hkbInternal_LuaPlus_LuaObject {
namespace hkbInternal
{
    struct lua_State;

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

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a443a0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const int, const hkbInternal::LuaPlus::LuaObject&, 0>(int key, const hkbInternal::LuaPlus::LuaObject& value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_int_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a445e0
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_int {
namespace hkbInternal
{
    struct lua_State;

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

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a445e0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const int, 0>(const hkbInternal::LuaPlus::LuaObject& key, int value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_int

// @f4 0x141a446a0
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_float {
namespace hkbInternal
{
    struct lua_State;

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

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a446a0
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const float, 0>(const hkbInternal::LuaPlus::LuaObject& key, float value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_float

// @f4 0x141a44750
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_bool {
namespace hkbInternal
{
    struct lua_State;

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

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(const KeyT key, const ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44750
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(const KeyT key, const ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const bool, 0>(const hkbInternal::LuaPlus::LuaObject& key, bool value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_bool

// @f4 0x141a44810
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_hkbInternal_LPCD_LuaNil {
namespace hkbInternal
{
    struct lua_State;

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

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44810
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const hkbInternal::LPCD::LuaNil&, 0>(const hkbInternal::LuaPlus::LuaObject& key, const hkbInternal::LPCD::LuaNil& value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_hkbInternal_LPCD_LuaNil

// @f4 0x141a448b0
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_hkbInternal_LuaPlus_LuaObject {
namespace hkbInternal {

struct HksObject
{
    uint64_t t;
    void* v;
};

struct lua_State;

namespace hks {
struct CallStack
{
    void growApiStack(lua_State* s, int n);
};
}

struct lua_State
{
    char header[0x18];
    hks::CallStack callStack;   // 0x18
    char pad[0x48 - 0x18 - 1];
    HksObject* top;             // 0x48
    char pad2[0x58 - 0x50];
    HksObject* limit;           // 0x58

    void push(const HksObject& o)
    {
        HksObject* p = top;
        p->t = o.t;
        p->v = o.v;
        top = p + 1;
    }
};

void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

namespace LuaPlus {

class LuaObject
{
public:
    template <class K, class V, int N> void SetByType(K key, V val);

    lua_State* m_state;         // 0x00
    HksObject m_object;         // 0x08
    LuaObject* m_next;          // 0x18
    LuaObject* m_prev;          // 0x20
};

// src: PC_PDB_2019 0x141a448b0
template <>
void LuaObject::SetByType<const LuaObject&, const LuaObject&, 0>(const LuaObject& key, const LuaObject& val)
{
    lua_State* s = m_state;
    if (s->top + 3 > s->limit)
        s->callStack.growApiStack(s, 3);
    s->push(m_object);
    s->push(key.m_object);
    s->push(val.m_object);
    hks_obj_settable(s, s->top - 3, s->top - 2, s->top - 1);
    s->top -= 3;
}

}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a44970
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_void {
namespace hkbInternal
{
	struct lua_State;

	struct HksObject
	{
		unsigned int t;
		void* v;
	};

	namespace hks
	{
		class CallStack
		{
		public:
			void growApiStack(lua_State* s, int n);

			void* m_records;
			void* m_lastrecord;
			void* m_current;
			void* m_current_lua_pc;
			void* m_hook_return_addr;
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

	struct lua_State
	{
		void* m_pad00[3];
		hks::CallStack m_callStack;
		hks::ApiStack m_apistack;
	};

	void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

	enum HksObjectType
	{
		TLIGHTUSERDATA = 2
	};

	namespace LuaPlus
	{
		class LuaObject
		{
		public:
			template <typename KeyT, typename ValueT, int N>
			void SetByType(KeyT key, ValueT val);

			lua_State* L;
			HksObject m_object;
		};

		inline void checkStack(lua_State* L, int n)
		{
			if (L->m_apistack.top + n > L->m_apistack.alloc_top)
			{
				L->m_callStack.growApiStack(L, n);
			}
		}

		inline void pushLightUserData(lua_State* L, void* p)
		{
			HksObject* const top = L->m_apistack.top;
			top->v = p;
			top->t = TLIGHTUSERDATA;
			L->m_apistack.top = top + 1;
		}

		inline void pushObject(lua_State* L, const HksObject& obj)
		{
			HksObject* const top = L->m_apistack.top;
			*top = obj;
			L->m_apistack.top = top + 1;
		}

		// src: PC_PDB_2019 0x141a44970
		template <>
		void LuaObject::SetByType<const LuaObject&, void*, 0>(const LuaObject& key, void* const val)
		{
			lua_State* const s = L;
			checkStack(s, 3);
			pushObject(s, m_object);
			pushObject(s, key.m_object);
			pushLightUserData(s, val);
			hks_obj_settable(s, s->m_apistack.top - 3, s->m_apistack.top - 2, s->m_apistack.top - 1);
			s->m_apistack.top -= 3;
		}
	}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_void

// @f4 0x141a44a20
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_char {
namespace hkbInternal
{
    struct lua_State;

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

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* s, int n);

            void* m_records;
            void* m_lastrecord;
            void* m_current;
            void* m_current_lua_pc;
            void* m_hook_return_addr;
            int m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        enum
        {
            TNIL = 0,
            TBOOLEAN = 1,
            TLIGHTUSERDATA = 2,
            TNUMBER = 3
        };
    }

    struct lua_State
    {
        void* m_global;
        void* m_cEnv;
        void* m_debugHook;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    // API stack pushes (hks inlines these).
    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnumber(lua_State* L, float n)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNUMBER;
        top->v.number = n;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushboolean(lua_State* L, bool b)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TBOOLEAN;
        top->v.boolean = b != 0;
        L->m_apistack.top = top + 1;
    }

    inline void hks_pushlightuserdata(lua_State* L, void* p)
    {
        HksObject* top = L->m_apistack.top;
        top->v.ptr = p;
        top->t = hks::TLIGHTUSERDATA;
        L->m_apistack.top = top + 1;
    }

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }

    inline void hks_checkstack(lua_State* L, int n)
    {
        if (L->m_apistack.top + n > L->m_apistack.alloc_top)
        {
            L->m_callStack.growApiStack(L, n);
        }
    }

    void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

    namespace LuaPlus
    {
        class LuaState;

        class LuaObject
        {
        public:
            lua_State* GetCState() const { return reinterpret_cast<lua_State*>(m_state); }

        private:
            template<typename KeyT, typename ValueT, int N>
            void SetByType(KeyT key, ValueT value);

        public:

            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
        };
    }
}

namespace hkbInternal
{
    namespace LPCD
    {
        struct LuaNil
        {
        };

        inline void Push(lua_State* L, int value) { hks_pushnumber(L, static_cast<float>(value)); }
        inline void Push(lua_State* L, float value) { hks_pushnumber(L, value); }
        inline void Push(lua_State* L, bool value) { hks_pushboolean(L, value); }
        inline void Push(lua_State* L, void* value) { hks_pushlightuserdata(L, value); }
        inline void Push(lua_State* L, const char* value) { hks_pushstring(L, value); }
        inline void Push(lua_State* L, const LuaNil&) { hks_pushnil(L); }
        inline void Push(lua_State* L, const LuaPlus::LuaObject& value) { hks_pushobject(L, value.m_object); }
    }
}

// Sets this[key] = value.
// src: PC_PDB_2019 0x141a44a20
template<typename KeyT, typename ValueT, int N>
void hkbInternal::LuaPlus::LuaObject::SetByType(KeyT key, ValueT value)
{
    lua_State* L = GetCState();
    hks_checkstack(L, 3);
    hks_pushobject(L, m_object);
    LPCD::Push(L, key);
    LPCD::Push(L, value);
    hks_obj_settable(L, L->m_apistack.top - 3, L->m_apistack.top - 2, L->m_apistack.top - 1);
    L->m_apistack.top -= 3;
}

template void hkbInternal::LuaPlus::LuaObject::SetByType<const hkbInternal::LuaPlus::LuaObject&, const char*, 0>(const hkbInternal::LuaPlus::LuaObject& key, const char* value);
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_hkbInternal_LuaPlus_LuaObject_char

// @f4 0x141a44d90
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_char_hkbInternal_LPCD_LuaNil_0 {
// src: PC_PDB_2019 0x141a44d90 (hkbInternal::LuaPlus::LuaObject::SetByType<const char*, const LPCD::LuaNil&>,
// Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp)
// table[key] = nil: pushes the table, the key and nil on the API stack, stores, then pops the table.

namespace hkbInternal
{
    struct lua_State;

    // src: Havok Script (tagged value: type tag, then the value)
    struct HksObject
    {
        unsigned int t;     // 00
        void* v;            // 08
    };

    enum
    {
        TNIL = 0
    };

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
    void hks_obj_settable(lua_State* s, const HksObject* t, const HksObject* key, const HksObject* val);

namespace hks
{
    // src: Havok Script (CallStack, reduced)
    class CallStack
    {
    public:
        void growApiStack(lua_State* s, int size);

        void* m_records;            // 00
        void* m_lastrecord;         // 08
        void* m_current;            // 10
        void* m_current_lua_pc;     // 18
        void* m_hook_return_addr;   // 20
        int m_hook_level;           // 28
    };

    // src: Havok Script (ApiStack)
    struct ApiStack
    {
        HksObject* top;         // 00
        HksObject* base;        // 08
        HksObject* alloc_top;   // 10
        HksObject* bottom;      // 18
    };
}

    // src: Havok Script (lua_State, reduced)
    struct lua_State
    {
        void* m_header[2];              // 00
        void* m_global;                 // 10
        hks::CallStack m_callStack;     // 18
        hks::ApiStack m_apistack;       // 48
    };

    inline void lua_checkstack(lua_State* s, int n)
    {
        if (s->m_apistack.top + n > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, n);
    }

    inline void lua_pushnil(lua_State* s)
    {
        HksObject* top = s->m_apistack.top;
        top->t = TNIL;
        s->m_apistack.top = top + 1;
    }

    inline void lua_pushstring(lua_State* s, const char* str)
    {
        if (str == 0)
            lua_pushnil(s);
        else
            hksi_lua_pushlstring(s, str, strlen(str));
    }

    inline void lua_settable(lua_State* s, int /*index: -3*/)
    {
        HksObject* top = s->m_apistack.top;
        hks_obj_settable(s, top - 3, top - 2, top - 1);
        s->m_apistack.top -= 2;
    }

    inline void lua_pop(lua_State* s, int n)
    {
        s->m_apistack.top -= n;
    }

namespace LPCD
{
    // src: PC_PDB_2019 (hkbInternal::LPCD::LuaNil)
    struct LuaNil
    {
    };

    inline void Push(lua_State* L, const char* value) { lua_pushstring(L, value); }
    inline void Push(lua_State* L, const LuaNil&) { lua_pushnil(L); }
}

namespace LuaPlus
{
    class LuaState;

    inline lua_State* LuaState_to_lua_State(LuaState* state) { return (lua_State*)state; }

    // src: PC_PDB_2019 (hkbInternal::LuaPlus::LuaObject)
    class LuaObject
    {
    private:
        template <typename KeyT, typename ValueT, int N>
        void SetByType(const KeyT key, ValueT val);

        LuaState* m_state;      // 00
        HksObject m_object;     // 08
        LuaObject* m_next;      // 18
        LuaObject* m_prev;      // 20
    };

    template <>
    void LuaObject::SetByType<const char*, const LPCD::LuaNil&, 0>(const char* const key, const LPCD::LuaNil& val)
    {
        lua_State* L = LuaState_to_lua_State(m_state);
        lua_checkstack(L, 3);
        HksObject* top = L->m_apistack.top;
        *top = m_object;
        L->m_apistack.top = top + 1;
        LPCD::Push(L, key);
        LPCD::Push(L, val);
        lua_settable(L, -3);
        lua_pop(L, 1);
    }
}
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_char_hkbInternal_LPCD_LuaNil_0

// @f4 0x141a44e50
namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_char_hkbInternal_LuaPlus_LuaObject {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    int              m_type;
    char             m_padding[4];
    unsigned __int64 m_value;
};

namespace hks {

struct ApiStack {
    HksObject* m_top;
    void*      m_padding;
    HksObject* m_last;
};

struct CallStack {
    char m_data[48];
    void growApiStack(lua_State* state, int count);
};

} // namespace hks

struct lua_State {
    char           m_chunk[0x18];
    hks::CallStack m_callStack;
    hks::ApiStack  m_apiStack;
    char           m_rest[0xE8];
};

void hksi_lua_pushlstring(lua_State* state, char const* str, size_t len);
void hks_obj_settable(lua_State* state, HksObject const* table, HksObject const* key, HksObject const* value);

namespace LuaPlus {

class LuaObject {
public:
    template <typename T, typename U, int N>
    void SetByType(T const key, U const& val);

    lua_State* m_state;
    HksObject  m_object;
};

// src: PC_PDB_2019 0x141a44e50
template <>
void LuaObject::SetByType<char const*, hkbInternal::LuaPlus::LuaObject const&, 0>(
    char const* const key, hkbInternal::LuaPlus::LuaObject const& val)
{
    lua_State* state = m_state;
    hks::ApiStack& stack = state->m_apiStack;
    if (stack.m_top + 3 > stack.m_last)
        state->m_callStack.growApiStack(state, 3);

    HksObject* table = stack.m_top;
    *table = m_object;
    HksObject* keyObject = table + 1;
    stack.m_top = keyObject;

    if (!key) {
        keyObject->m_type = 0;
        stack.m_top = keyObject + 1;
    } else {
        hksi_lua_pushlstring(state, key, strlen(key));
    }

    HksObject* top = stack.m_top;
    *top = val.m_object;
    stack.m_top = ++top;

    hks_obj_settable(state, top - 3, top - 2, top - 1);
    stack.m_top -= 3;
}

} // namespace LuaPlus
} // namespace hkbInternal
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_SetByType_char_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a45340
namespace ns_hkbInternal_hks_CallStack_functionCall_1 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct HksClosure;
struct HksGlobal;
}

// src: PC_PDB_2019 value type and reasoned closure member.
union HksValue
{
    hks::HksClosure* closure;
    uint64_t bits;
};

// src: PC_PDB_2019 0x141a45340
struct HksObject
{
    unsigned int t;
    HksValue v;
};

// src: PC_PDB_2019 0x141a45340
struct hksInstruction
{
    unsigned int code;
};

namespace ktl
{
template <class T>
void krotate(T* first, int count, int shift); // src: PC_PDB_2019 0x141a45a60
}

namespace hks
{
// src: Reasoned from the object header and closure metadata layout.
struct ChunkHeader
{
    ChunkHeader* next;
    uint64_t metadata;
};

// src: Lua vararg flags.
enum VarargFlags
{
    IsVararg = 2,
    NeedsArgTable = 4
};

// src: Reasoned from the nil values used to initialize missing arguments.
const unsigned int NilType = 0;

// src: PC_PDB_2019 type name and reasoned closure metadata layout.
#pragma pack(push, 1)
struct HksClosure
{
    ChunkHeader header;
    uint64_t closureData;
    uint64_t debugData;
    uint64_t codeData;
    uint64_t constantData;
    uint8_t upvalueCount;
    uint16_t frameSize;  // src: Reasoned from the number of stack slots reserved.
    uint8_t varargFlags; // src: Lua vararg flags.
    uint8_t numParams;   // src: Reasoned from the number of fixed arguments.
};
#pragma pack(pop)

// src: PC_PDB_2019 type name and reasoned API stack positions.
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* storage;
};

// src: PC_PDB_2019 0x141a45340
class CallStack
{
public:
    template <int adjustArguments>
    HksObject* functionCall(lua_State* s, int numExpectedReturns, HksObject* function,
                            HksObject* arg_end, const hksInstruction* retaddr);

    void growApiStack(lua_State* s, int extraSlots); // src: PC_PDB_2019 0x141a076a0

private:
    // src: PC_PDB_2019 type name and reasoned activation record fields.
    struct ActivationRecord
    {
        HksObject* callerBase;
        const hksInstruction* returnAddress;
        uint16_t tailCallDepth;
        uint16_t numVarargs;
        int numExpectedReturns;
    };

    void grow(lua_State* s); // src: PC_PDB_2019 0x141a07420
    void createArgTable(lua_State* s, HksClosure* closure, HksObject* argTable,
                        HksObject* function); // src: PC_PDB_2019 0x141a07540

    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
};
}

// src: PC_PDB_2019 0x141a45340
struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

namespace hks
{
// src: PC_PDB_2019 0x141a45340
template <>
HksObject* CallStack::functionCall<1>(lua_State* s, int numExpectedReturns, HksObject* function,
                                      HksObject* arg_end, const hksInstruction* retaddr)
{
    ActivationRecord* record = m_current + 1;
    if (record == m_lastrecord) {
        grow(s);
        record = m_current + 1;
    }
    m_current = record;
    record->callerBase = s->m_apistack.base; // Q14: Initialize the saved base before the return count.
    record->numExpectedReturns = numExpectedReturns;
    record->returnAddress = retaddr;
    record->tailCallDepth = 0;
    record->numVarargs = 0;

    HksClosure* closure = function->v.closure;
    ptrdiff_t numArgs = arg_end - function;
    int frameSize = closure->frameSize;
    int numParams = closure->numParams;
    HksObject* neededTop = arg_end + 1 + frameSize;
    if (neededTop > s->m_apistack.limit) {
        ptrdiff_t functionOffset = function - s->m_apistack.storage;
        ptrdiff_t endOffset = arg_end - s->m_apistack.storage;
        growApiStack(s, static_cast<int>(neededTop - s->m_apistack.top));
        function = s->m_apistack.storage + functionOffset;
        arg_end = s->m_apistack.storage + endOffset;
    }

    HksObject* base = function + 1;
    if (closure->varargFlags & IsVararg) {
        int extraArgs = static_cast<int>(arg_end - numParams - base);
        int numVarargs = extraArgs > 0 ? extraArgs : 0;
        if (numVarargs != 0) {
            m_current->numVarargs = static_cast<uint16_t>(numVarargs);
            ktl::krotate(function, static_cast<int>(numArgs), numVarargs);
            base += numVarargs;
        }

        if (closure->varargFlags & NeedsArgTable) {
            createArgTable(s, closure, base + numParams, function);
        } else {
            (base + numParams)->t = NilType;
        }
    }

    s->m_apistack.base = base;
    HksObject* fixedEnd = base + numParams;
    while (arg_end < fixedEnd) {
        arg_end->t = NilType;
        ++arg_end;
    }
    s->m_apistack.top = base + frameSize;
    return base;
}
}
}
}   // namespace ns_hkbInternal_hks_CallStack_functionCall_1

// @f4 0x141a455b0
namespace ns_hkbInternal_hks_getMemoryGeneric_hkbInternal_hks_getMemoryAllocator_1 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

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

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a455b0
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryAllocator, true>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace ns_hkbInternal_hks_getMemoryGeneric_hkbInternal_hks_getMemoryAllocator_1

// @f4 0x141a45660
namespace ns_hkbInternal_hks_getMemoryGeneric_hkbScriptInternal {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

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

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a45660
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryNoHeaderAllocator, true>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace ns_hkbInternal_hks_getMemoryGeneric_hkbScriptInternal

// @f4 0x141a45710
namespace ns_hkbInternal_hks_getMemoryGeneric_hkbScriptInternal_2 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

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

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a45710
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryNoHeaderAllocator, false>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace ns_hkbInternal_hks_getMemoryGeneric_hkbScriptInternal_2

// @f4 0x141a457b0
namespace ns_hkbInternal_hks_getMemoryGeneric_hkbScriptInternal_3 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
        };

        enum GC_Call_Type
        {
            GC_CALL_TYPE_EMERGENCY = 2
        };

        class MemoryManager
        {
        public:
            void* allocate(size_t size, AllocTypes type);
            void* allocateNoHeader(size_t size, AllocTypes type);
            void* allocateNonSweptMemory(size_t size, AllocTypes type);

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

        class GarbageCollector
        {
        public:
            void checkStep(lua_State* s, size_t steps);
            int stepNonIncremental(lua_State* s, GC_Call_Type type);
        };

        struct HksGlobal
        {
            MemoryManager    m_memory;
            GarbageCollector m_collector;
        };

        int OutOfMemoryError(lua_State* s, size_t size);

        struct getMemoryAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocate(size, type); }
        };

        struct getMemoryNoHeaderAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNoHeader(size, type); }
        };

        struct getMemoryNoSweepAllocator
        {
            static void* get(MemoryManager& m, size_t size, AllocTypes type) { return m.allocateNonSweptMemory(size, type); }
        };
    }

    struct lua_State
    {
        uint64_t        m_header[2];
        hks::HksGlobal* m_global;
    };

    namespace hks
    {
        // Allocates through ALLOCATOR, collecting garbage between up to three attempts;
        // with RAISE_ERROR it then reports out-of-memory and keeps trying, otherwise it returns null.
        // src: PC_PDB_2019 0x141a457b0
        template<class ALLOCATOR, bool RAISE_ERROR>
        void* getMemoryGeneric(lua_State* s, size_t size, AllocTypes type)
        {
            HksGlobal* g = s->m_global;
            if (size == 0)
            {
                return 0;
            }
            g->m_collector.checkStep(s, 1);
            int tries = 3;
            do
            {
                --tries;
                void* mem = ALLOCATOR::get(g->m_memory, size, type);
                if (mem)
                {
                    return mem;
                }
                if (tries == 0)
                {
                    if (!RAISE_ERROR)
                    {
                        return 0;
                    }
                    OutOfMemoryError(s, size);
                    tries = 3;
                }
                s->m_global->m_collector.stepNonIncremental(s, GC_CALL_TYPE_EMERGENCY);
            } while (tries != 0);
            return 0;
        }

        template void* getMemoryGeneric<getMemoryNoSweepAllocator, true>(lua_State* s, size_t size, AllocTypes type);
    }
}
}   // namespace ns_hkbInternal_hks_getMemoryGeneric_hkbScriptInternal_3

// @f4 0x141a45860
namespace ns_hkMemHeapBlockFree_char {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMemHeapBlockFree_char(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkMemHeapBlockFree_char

// @f4 0x141a45930
namespace ns_hkbInternal_ktl_hksSwap_hkbInternal_hks_CallStack {
struct Block
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void hkbInternal_ktl_hksSwap_hkbInternal_hks_CallStack(Block* a, Block* b)
{
    Block temp = *a;
    *a = *b;
    *b = temp;
}
}   // namespace ns_hkbInternal_ktl_hksSwap_hkbInternal_hks_CallStack

// @f4 0x141a45a60
namespace ns_hkbInternal_ktl_krotate_hkbInternal_HksObject {
// src: PC_PDB_2019 0x141a45a60

namespace hkbInternal {
typedef struct {
    unsigned long long raw;
} HksValue;
typedef struct {
    unsigned int t;
    unsigned int pad;
    HksValue v;
} HksObject;
namespace ktl {
template <class T>
static __forceinline void rev(T* b, int count)
{
    for (int i = 0; i < count / 2; ++i) {
        int j = count - 1 - i;
        T t = b[i];
        b[i] = b[j];
        b[j] = t;
    }
}

template <class T>
void krotate(T* array, int size, int amount)
{
    int first = size - amount;
    rev(array, first);
    rev(array + first, amount);
    rev(array, size);
}
template void krotate<HksObject>(HksObject*, int, int);
}
}
}   // namespace ns_hkbInternal_ktl_krotate_hkbInternal_HksObject

// @f4 0x141a45b80
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeAdd {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 3
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* hkbInternal_hks_OpcodeAdd_name;

static __forceinline bool toNumber(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a45b80
hkbInternal::HksObject operator_outofline(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject a,
    hkbInternal::HksObject b,
    const hkbInternal::hksInstruction* pc) {
    float fa;
    float fb;
    if (toNumber(a, fa) && toNumber(b, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fb + fa;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &a, &b, hkbInternal::hks::MM_OP, hkbInternal_hks_OpcodeAdd_name, pc);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeAdd

// @f4 0x141a45cd0
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeDiv {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 6
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* hkbInternal_hks_OpcodeDiv_name;

static __forceinline bool toNumber(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a45cd0
hkbInternal::HksObject operator_outofline(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject a,
    hkbInternal::HksObject b,
    const hkbInternal::hksInstruction* pc) {
    float fa;
    float fb;
    if (toNumber(a, fa) && toNumber(b, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fa / fb;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &a, &b, hkbInternal::hks::MM_OP, hkbInternal_hks_OpcodeDiv_name, pc);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeDiv

// @f4 0x141a45fb0
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeMul {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 5
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* hkbInternal_hks_OpcodeMul_name;

static __forceinline bool toNumber(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a45fb0
hkbInternal::HksObject operator_outofline(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject a,
    hkbInternal::HksObject b,
    const hkbInternal::hksInstruction* pc) {
    float fa;
    float fb;
    if (toNumber(a, fa) && toNumber(b, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fb * fa;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &a, &b, hkbInternal::hks::MM_OP, hkbInternal_hks_OpcodeMul_name, pc);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeMul

// @f4 0x141a46100
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodePow {
// src: PC_PDB_2019 0x141a46100
namespace hkbInternal {

struct lua_State;
struct hksInstruction { unsigned int code; };

namespace hks {
struct InternString
{
    void* pUnknown00;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[4];
};
}

union HksValue
{
    float number;
    hks::InternString* str;
    void* ptr;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {
struct ChunkHeader { void* pUnknown00; void* pUnknown08; };
struct HksGlobal;
struct CallStack
{
    void* pUnknown00; void* pUnknown08; void* pUnknown10; void* pUnknown18; void* pUnknown20; void* pUnknown28;
    void growApiStack(lua_State* s, int n);
};
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
enum Metamethod { TM_POW = 8 };
int stringToNumber(const char* s, unsigned __int64 len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod m, const char* op, const hksInstruction* PC);
struct OpcodePow {};
template <class Op> HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC);
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

}

// operator symbol string for the power opcode ("^")
extern const char* hkbInternal_hks_OpcodePow_name;

namespace hkbInternal { namespace hks {

static __forceinline bool toNumber(const HksObject& o, float& out)
{
    unsigned int type = o.t & 0xf;
    if (type == 3) { out = o.v.number; return true; }
    if (type == 4)
    {
        InternString* str = o.v.str;
        float tmp;
        if (stringToNumber(str->m_data, str->m_lengthbits & 0x3fffffffffffffffULL, tmp) == 0)
            return false;
        out = tmp;
        return true;
    }
    return false;
}

template <>
HksObject operator_outofline<OpcodePow>(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC)
{
    float a, b;
    if (toNumber(left, a) && toNumber(right, b))
    {
        HksObject r;
        r.v.number = powf(a, b);
        r.t = 3;
        return r;
    }
    if (s->m_apistack.top + 3 > s->m_apistack.alloc_top)
        s->m_callStack.growApiStack(s, 3);
    callBinaryHandler(s, &left, &right, TM_POW, hkbInternal_hks_OpcodePow_name, PC);
    HksObject* top = s->m_apistack.top;
    HksObject r = top[-1];
    s->m_apistack.top = top - 1;
    return r;
}

}}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodePow

// @f4 0x141a46260
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeSub {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 4
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* hkbInternal_hks_OpcodeSub_name;

static __forceinline bool toNumber(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a46260
hkbInternal::HksObject operator_outofline(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject a,
    hkbInternal::HksObject b,
    const hkbInternal::hksInstruction* pc) {
    float fa;
    float fb;
    if (toNumber(a, fa) && toNumber(b, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fa - fb;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &a, &b, hkbInternal::hks::MM_OP, hkbInternal_hks_OpcodeSub_name, pc);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeSub

// @f4 0x141a463b0
namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeUnm {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 11
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* hkbInternal_hks_OpcodeUnm_name;

static __forceinline bool toNumber(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a463b0
hkbInternal::HksObject operator_outofline(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject a,
    hkbInternal::HksObject b,
    const hkbInternal::hksInstruction* pc) {
    float fa;
    float fb;
    if (toNumber(a, fa) && toNumber(b, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = -fa;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &a, &b, hkbInternal::hks::MM_OP, hkbInternal_hks_OpcodeUnm_name, pc);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace ns_hkbInternal_hks_operator_cast_outofline_hkbInternal_hks_OpcodeUnm

// @f4 0x141a46500
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readBytes_1 {
namespace hkbInternal {

struct lua_State;

namespace hks {

class BytecodeReader
{
public:
    class Reader
    {
    public:
        enum StreamState { STREAM_OK = 0, STREAM_END = 1 };
    protected:
        void getMore();
        void signalError(const char* msg);
        template <int N>
        int readBytes(char* destination, uint64_t count);

        BytecodeReader* m_owner;        // 0x00
        lua_State* m_state;             // 0x08
        void* m_reader;                 // 0x10
        void* m_readerData;             // 0x18
        uint64_t m_bytesRemaining;      // 0x20
        const char* m_bufferPos;        // 0x28
        StreamState m_streamState;      // 0x30
        int m_endianSwap;               // 0x34
        uint32_t m_sizeTSize;           // 0x38
        char* m_stringbuffer;           // 0x40
        uint64_t m_stringbuffersize;    // 0x48
        uint64_t m_offset;              // 0x50
    };
};

// src: PC_PDB_2019 0x141a46500
template <>
int BytecodeReader::Reader::readBytes<1>(char* destination, uint64_t count)
{
    if (m_bytesRemaining >= count)
    {
        memcpy(destination, m_bufferPos, count);
        m_bytesRemaining -= count;
        m_bufferPos += count;
        m_offset += count;
        return 1;
    }
    while (count)
    {
        uint64_t n = m_bytesRemaining;
        if (n)
        {
            if (n > count)
                n = count;
            memcpy(destination, m_bufferPos, n);
            m_bytesRemaining -= n;
            m_bufferPos += n;
            m_offset += n;
            destination += n;
            count -= n;
            if (!count)
                break;
        }
        getMore();
        if (m_streamState == STREAM_END)
        {
            signalError("unexpected end");
            return 0;
        }
    }
    return 1;
}

}}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readBytes_1

// @f4 0x141a465d0
namespace ns_hkbInternal_hks_BytecodeReader_Reader_readBytes_0 {
struct Stream
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t available;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t consumed;
};

void hkbInternal_hks_BytecodeReader_Reader_getMore(Stream* stream);
void hkbInternal_hks_BytecodeReader_Reader_signalError(Stream* stream, const char* message);

int hkbInternal_hks_BytecodeReader_Reader_readBytes_0(Stream* stream, uint64_t unused, uint64_t count)
{
    uint64_t available = stream->available;
    if (available >= count) {
        stream->unk28 += count;
        stream->available = available - count;
        stream->consumed += count;
        return 1;
    }

    if (count == 0)
        return 1;

    for (;;) {
        uint64_t remaining = stream->available;
        if (remaining != 0) {
            uint64_t chunk = remaining;
            if (chunk > count)
                chunk = count;
            stream->unk28 += chunk;
            stream->consumed += chunk;
            stream->available = remaining - chunk;
            count -= chunk;
            if (count == 0)
                return 1;
        }
        hkbInternal_hks_BytecodeReader_Reader_getMore(stream);
        if (stream->unk30 == 1) {
            hkbInternal_hks_BytecodeReader_Reader_signalError(stream, "unexpected end");
            return 0;
        }
        if (count == 0)
            return 1;
    }
}
}   // namespace ns_hkbInternal_hks_BytecodeReader_Reader_readBytes_0

// @f4 0x141a46680
namespace ns_hkbInternal_hks_StructInst_setHksObjectPosOffset_1 {
// src: PC_PDB_2019 0x141a46680
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
struct GarbageCollector { char pad[0x60]; int m_state; };
}
struct HksGlobalX { char pad[0x58]; hks::GarbageCollector gc; };
struct lua_State { char pad[0x10]; HksGlobalX* m_global; };
namespace hks {
struct StructInst { char pad[0x10]; };
void hkbInternal_hks_GarbageCollector_writeBarrier(GarbageCollector* gc, StructInst* self, const HksObject* obj);
void hkbInternal_hks_StructInst_setHksObjectPosOffset_1(StructInst* self, lua_State* s, unsigned int offset, const HksObject* obj)
{
  unsigned char* base = (unsigned char*)self;
  unsigned char* tag = base + (offset & 7);
  tag[0x10 + ((unsigned long long)offset & ~7ull) * 8] = (unsigned char)(obj->t & 0xf);
  *(unsigned long long*)(base + 0x10 + (unsigned long long)offset * 8) = obj->v;
  GarbageCollector* gc = &s->m_global->gc;
  if (gc->m_state == 1)
    hkbInternal_hks_GarbageCollector_writeBarrier(gc, self, obj);
}
}
}
}   // namespace ns_hkbInternal_hks_StructInst_setHksObjectPosOffset_1

// @f4 0x141a46710
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Entry {
struct Object;

struct Object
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
    virtual void vf14(void*);
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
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
    virtual void vf53(void*);
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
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
    virtual void vf92(void*);
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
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
    virtual void vf131(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Entry(Object* apArg1, void* apArg2)
{
    apArg1->vf53(apArg2);
    apArg1->vf92(apArg2);
    apArg1->vf14(apArg2);
    apArg1->vf131(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Entry

// @f4 0x141a46760
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction {
struct Object;

struct Object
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
    virtual void vf20(void*);
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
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
    virtual void vf59(void*);
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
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
    virtual void vf98(void*);
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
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
    virtual void vf137(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction(Object* apArg1, void* apArg2)
{
    apArg1->vf59(apArg2);
    apArg1->vf98(apArg2);
    apArg1->vf20(apArg2);
    apArg1->vf137(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_hksInstruction

// @f4 0x141a467c0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_u_int {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7(void*);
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
    virtual void vf23();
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
    virtual void vf46(void*);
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
    virtual void vf62();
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
    virtual void vf85(void*);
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
    virtual void vf101();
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
    virtual void vf124(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_u_int(Object* apArg1, void* apArg2)
{
    apArg1->vf46(apArg2);
    apArg1->vf85(apArg2);
    apArg1->vf7(apArg2);
    apArg1->vf124(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_u_int

// @f4 0x141a46810
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_hks_Method {
struct Object;

struct Object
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
    virtual void vf18(void*);
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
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
    virtual void vf57(void*);
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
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
    virtual void vf96(void*);
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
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
    virtual void vf135(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_hks_Method(Object* apArg1, void* apArg2)
{
    apArg1->vf57(apArg2);
    apArg1->vf96(apArg2);
    apArg1->vf18(apArg2);
    apArg1->vf135(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_hks_Method

// @f4 0x141a46870
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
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
    virtual void vf23();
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
    virtual void vf45(void*);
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
    virtual void vf62();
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
    virtual void vf84(void*);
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
    virtual void vf101();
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
    virtual void vf123(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString(Object* apArg1, void* apArg2)
{
    apArg1->vf45(apArg2);
    apArg1->vf84(apArg2);
    apArg1->vf6(apArg2);
    apArg1->vf123(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_hks_InternString

// @f4 0x141a468c0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_HksObject {
struct Object;

struct Object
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
    virtual void vf19(void*);
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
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
    virtual void vf58(void*);
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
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
    virtual void vf97(void*);
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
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
    virtual void vf136(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_HksObject(Object* apArg1, void* apArg2)
{
    apArg1->vf58(apArg2);
    apArg1->vf97(apArg2);
    apArg1->vf19(apArg2);
    apArg1->vf136(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_Array_hkbInternal_HksObject

// @f4 0x141a46920
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbScriptInternal {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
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
    virtual void vf23();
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
    virtual void vf44(void*);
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
    virtual void vf62();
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
    virtual void vf83(void*);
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
    virtual void vf101();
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
    virtual void vf122(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbScriptInternal(Object* apArg1, void* apArg2)
{
    apArg1->vf44(apArg2);
    apArg1->vf83(apArg2);
    apArg1->vf5(apArg2);
    apArg1->vf122(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbScriptInternal

// @f4 0x141a46970
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_CallStack_ActivationRecord {
struct Object;

struct Object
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
    virtual void vf16(void*);
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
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
    virtual void vf55(void*);
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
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
    virtual void vf94(void*);
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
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
    virtual void vf133(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_CallStack_ActivationRecord(Object* apArg1, void* apArg2)
{
    apArg1->vf55(apArg2);
    apArg1->vf94(apArg2);
    apArg1->vf16(apArg2);
    apArg1->vf133(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_CallStack_ActivationRecord

// @f4 0x141a469d0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ApiStack {
struct Object;

struct Object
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
    virtual void vf23();
    virtual void vf24(void*);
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
    virtual void vf62();
    virtual void vf63(void*);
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
    virtual void vf101();
    virtual void vf102(void*);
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
    virtual void vf140();
    virtual void vf141(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ApiStack(Object* apArg1, void* apArg2)
{
    apArg1->vf63(apArg2);
    apArg1->vf102(apArg2);
    apArg1->vf24(apArg2);
    apArg1->vf141(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ApiStack

// @f4 0x141a46a30
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_DebugInfo {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a46a30
        template void Visitor::visit_item<Method::DebugInfo>(Method::DebugInfo* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_DebugInfo

// @f4 0x141a46ae0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector_GreyStack {
struct Object;

struct Object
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
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30(void*);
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
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68(void*);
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
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107(void*);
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
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector_GreyStack(Object* apArg1, void* apArg2)
{
    apArg1->vf68(apArg2);
    apArg1->vf107(apArg2);
    apArg1->vf30(apArg2);
    apArg1->vf146(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector_GreyStack

// @f4 0x141a46b40
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a46b40
        template void Visitor::visit_item<HashTable>(HashTable* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HashTable

// @f4 0x141a46bf0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a46bf0
        template void Visitor::visit_item<HksClosure>(HksClosure* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure

// @f4 0x141a46ca0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksGlobal {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a46ca0
        template void Visitor::visit_item<HksGlobal>(HksGlobal* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksGlobal

// @f4 0x141a46d50
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_HksObject {
struct Object;

struct Object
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


void hkbInternal_hks_Visitor_visit_item_hkbInternal_HksObject(Object* apArg1, void* apArg2)
{
    apArg1->vf62(apArg2);
    apArg1->vf101(apArg2);
    apArg1->vf23(apArg2);
    apArg1->vf140(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_HksObject

// @f4 0x141a46db0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_LocalInfo {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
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
    virtual void vf23();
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
    virtual void vf43(void*);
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
    virtual void vf62();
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
    virtual void vf82(void*);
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
    virtual void vf101();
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
    virtual void vf121(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_LocalInfo(Object* apArg1, void* apArg2)
{
    apArg1->vf43(apArg2);
    apArg1->vf82(apArg2);
    apArg1->vf4(apArg2);
    apArg1->vf121(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method_LocalInfo

// @f4 0x141a46e00
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method {
// src: PC_PDB_2019 0x141a46e00
// hkbInternal::hks::Visitor::visit_item<Method> (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): announces the
// compiled Lua function, and the first time it is seen records it and walks it (the slot names are reasoned).

namespace hkbInternal {

struct lua_State;

namespace hks {

    struct Method;

    // src: PC_PDB_2019 (hkbInternal::hks::Visitor)
    class Visitor
    {
    public:
        // src: PC_PDB_2019 (Visitor::Node, a binary search tree of visited objects)
        struct Node
        {
            bool contains(const void* p)
            {
                if (p < key && left)
                    return left->contains(p);
                if (p > key && right)
                    return right->contains(p);
                return p == key;
            }

            const void* key;    // 00
            Node* left;         // 08
            Node* right;        // 10
        };

        virtual ~Visitor();
        virtual void Unk001();
        virtual void Unk002();
        virtual void Unk003();
        virtual void Unk004();
        virtual void Unk005();
        virtual void Unk006();
        virtual void Unk007();
        virtual void Unk008();
        virtual void Unk009();
        virtual void Unk010();
        virtual void Unk011();
        virtual void Unk012();
        virtual void Unk013();
        virtual void Unk014();
        virtual void Unk015();
        virtual void Unk016();
        virtual void Unk017();
        virtual void Unk018();
        virtual void Unk019();
        virtual void Unk020();
        virtual void Unk021();
        virtual void Unk022();
        virtual void Unk023();
        virtual void Unk024();
        virtual void Unk025();
        virtual void Unk026();
        virtual void Unk027();
        virtual void Unk028();
        virtual void Unk029();
        virtual void Unk030();
        virtual void Unk031();
        virtual void Unk032();
        virtual void visit(Method* obj);    // slot 33
        virtual void Unk034();
        virtual void Unk035();
        virtual void Unk036();
        virtual void Unk037();
        virtual void Unk038();
        virtual void Unk039();
        virtual void Unk040();
        virtual void Unk041();
        virtual void Unk042();
        virtual void Unk043();
        virtual void Unk044();
        virtual void Unk045();
        virtual void Unk046();
        virtual void Unk047();
        virtual void Unk048();
        virtual void Unk049();
        virtual void Unk050();
        virtual void Unk051();
        virtual void Unk052();
        virtual void Unk053();
        virtual void Unk054();
        virtual void Unk055();
        virtual void Unk056();
        virtual void Unk057();
        virtual void Unk058();
        virtual void Unk059();
        virtual void Unk060();
        virtual void Unk061();
        virtual void Unk062();
        virtual void Unk063();
        virtual void Unk064();
        virtual void Unk065();
        virtual void Unk066();
        virtual void Unk067();
        virtual void Unk068();
        virtual void Unk069();
        virtual void Unk070();
        virtual void enter(Method* obj);    // slot 71
        virtual void Unk072();
        virtual void Unk073();
        virtual void Unk074();
        virtual void Unk075();
        virtual void Unk076();
        virtual void Unk077();
        virtual void Unk078();
        virtual void Unk079();
        virtual void Unk080();
        virtual void Unk081();
        virtual void Unk082();
        virtual void Unk083();
        virtual void Unk084();
        virtual void Unk085();
        virtual void Unk086();
        virtual void Unk087();
        virtual void Unk088();
        virtual void Unk089();
        virtual void Unk090();
        virtual void Unk091();
        virtual void Unk092();
        virtual void Unk093();
        virtual void Unk094();
        virtual void Unk095();
        virtual void Unk096();
        virtual void Unk097();
        virtual void Unk098();
        virtual void Unk099();
        virtual void Unk100();
        virtual void Unk101();
        virtual void Unk102();
        virtual void Unk103();
        virtual void Unk104();
        virtual void Unk105();
        virtual void Unk106();
        virtual void Unk107();
        virtual void Unk108();
        virtual void Unk109();
        virtual void visitChildren(Method* obj);    // slot 110
        virtual void Unk111();
        virtual void Unk112();
        virtual void Unk113();
        virtual void Unk114();
        virtual void Unk115();
        virtual void Unk116();
        virtual void Unk117();
        virtual void Unk118();
        virtual void Unk119();
        virtual void Unk120();
        virtual void Unk121();
        virtual void Unk122();
        virtual void Unk123();
        virtual void Unk124();
        virtual void Unk125();
        virtual void Unk126();
        virtual void Unk127();
        virtual void Unk128();
        virtual void Unk129();
        virtual void Unk130();
        virtual void Unk131();
        virtual void Unk132();
        virtual void Unk133();
        virtual void Unk134();
        virtual void Unk135();
        virtual void Unk136();
        virtual void Unk137();
        virtual void Unk138();
        virtual void Unk139();
        virtual void Unk140();
        virtual void Unk141();
        virtual void Unk142();
        virtual void Unk143();
        virtual void Unk144();
        virtual void Unk145();
        virtual void Unk146();
        virtual void Unk147();
        virtual void Unk148();
        virtual void leave(Method* obj);    // slot 149

    protected:
        bool isVisited(const void* obj) { return visited && visited->contains(obj); }
        void addToVisitedList(const void* obj);

        template <class T>
        void visit_item(T* obj);

        Node* visited;          // 08
        lua_State* m_state;     // 10
    };

    template <class T>
    void Visitor::visit_item(T* obj)
    {
        enter(obj);
        if (obj && !isVisited(obj)) {
            addToVisitedList(obj);
            visitChildren(obj);
            visit(obj);
            leave(obj);
        }
    }

    template void Visitor::visit_item<Method>(Method* obj);

}
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_Method

// @f4 0x141a46eb0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure_MethodCache {
struct Object;

struct Object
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
    virtual void vf21(void*);
    virtual void vf22();
    virtual void vf23();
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
    virtual void vf60(void*);
    virtual void vf61();
    virtual void vf62();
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
    virtual void vf99(void*);
    virtual void vf100();
    virtual void vf101();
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
    virtual void vf138(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure_MethodCache(Object* apArg1, void* apArg2)
{
    apArg1->vf60(apArg2);
    apArg1->vf99(apArg2);
    apArg1->vf21(apArg2);
    apArg1->vf138(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_HksClosure_MethodCache

// @f4 0x141a46f10
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ProtoList {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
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
    virtual void vf23();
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
    virtual void vf41(void*);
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
    virtual void vf62();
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
    virtual void vf80(void*);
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
    virtual void vf101();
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
    virtual void vf119(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ProtoList(Object* apArg1, void* apArg2)
{
    apArg1->vf41(apArg2);
    apArg1->vf80(apArg2);
    apArg1->vf2(apArg2);
    apArg1->vf119(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ProtoList

// @f4 0x141a46f60
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_CClosure {
struct Object;

struct Object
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
    virtual void vf10(void*);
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
    virtual void vf23();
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
    virtual void vf49(void*);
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
    virtual void vf62();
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
    virtual void vf88(void*);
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
    virtual void vf101();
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
    virtual void vf127(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_CClosure(Object* apArg1, void* apArg2)
{
    apArg1->vf49(apArg2);
    apArg1->vf88(apArg2);
    apArg1->vf10(apArg2);
    apArg1->vf127(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_CClosure

// @f4 0x141a46fb0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Closure {
typedef void (*Callback0V)(void);
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Closure(int64_t *argument1,uint64_t argument2)
{
  ((Callback0V)(*(uint64_t *)(*argument1 + 400)))();
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x2c8)))((uint64_t)(argument1), (uint64_t)(argument2));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x58)))((uint64_t)(argument1), (uint64_t)(argument2));
                     ((Callback2V)(*(uint64_t *)(*argument1 + 0x400)))((uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Closure

// @f4 0x141a47000
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_State {
struct Object;

struct Object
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
    virtual void vf13(void*);
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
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
    virtual void vf52(void*);
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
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
    virtual void vf91(void*);
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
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
    virtual void vf130(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_State(Object* apArg1, void* apArg2)
{
    apArg1->vf52(apArg2);
    apArg1->vf91(apArg2);
    apArg1->vf13(apArg2);
    apArg1->vf130(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_State

// @f4 0x141a47050
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Table {
struct Object;

struct Object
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
    virtual void vf12(void*);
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
    virtual void vf23();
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
    virtual void vf51(void*);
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
    virtual void vf62();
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
    virtual void vf90(void*);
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
    virtual void vf101();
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
    virtual void vf129(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Table(Object* apArg1, void* apArg2)
{
    apArg1->vf51(apArg2);
    apArg1->vf90(apArg2);
    apArg1->vf12(apArg2);
    apArg1->vf129(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Table

// @f4 0x141a470a0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Userdata {
struct Object;

struct Object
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
    virtual void vf9(void*);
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
    virtual void vf23();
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
    virtual void vf48(void*);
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
    virtual void vf62();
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
    virtual void vf87(void*);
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
    virtual void vf101();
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
    virtual void vf126(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Userdata(Object* apArg1, void* apArg2)
{
    apArg1->vf48(apArg2);
    apArg1->vf87(apArg2);
    apArg1->vf9(apArg2);
    apArg1->vf126(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_ResumeData_Userdata

// @f4 0x141a470f0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector_ResumeStack {
struct Object;

struct Object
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
    virtual void vf15(void*);
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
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
    virtual void vf54(void*);
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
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
    virtual void vf93(void*);
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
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
    virtual void vf132(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector_ResumeStack(Object* apArg1, void* apArg2)
{
    apArg1->vf54(apArg2);
    apArg1->vf93(apArg2);
    apArg1->vf15(apArg2);
    apArg1->vf132(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector_ResumeStack

// @f4 0x141a47140
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a47140
        template void Visitor::visit_item<UserData>(UserData* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UserData

// @f4 0x141a471f0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector_WeakStack {
struct Object;

struct Object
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
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31(void*);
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
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69(void*);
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
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108(void*);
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
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector_WeakStack(Object* apArg1, void* apArg2)
{
    apArg1->vf69(apArg2);
    apArg1->vf108(apArg2);
    apArg1->vf31(apArg2);
    apArg1->vf147(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector_WeakStack

// @f4 0x141a47250
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_WeakStack_Entry {
// src: PC_PDB_2019 0x141a47250 (hkbInternal::hks::Visitor::visit_item<hkbInternal::hks::WeakStack_Entry>): visits a weak-stack
// entry once (the visited set is a binary tree of addresses), then hands it to the visitor's per-type callbacks.

namespace hkbInternal
{
	struct lua_State;

	namespace hks
	{
		struct HashTable;

		// src: PC_PDB_2019 (WeakStack_Entry)
		struct WeakStack_Entry
		{
			int m_weakness;          // 00
			HashTable* m_table;      // 08
		};

		// src: PC_PDB_2019 (Visitor, reduced to the virtual slots used here)
		class Visitor
		{
		public:
			struct Node
			{
				bool contains(const void* p);

				const void* m_key;   // 00
				Node* m_left;        // 08
				Node* m_right;       // 10
			};

			virtual void VirtualSlot00();
			virtual void VirtualSlot01();
			virtual void VirtualSlot02();
			virtual void VirtualSlot03();
			virtual void VirtualSlot04();
			virtual void VirtualSlot05();
			virtual void VirtualSlot06();
			virtual void VirtualSlot07();
			virtual void VirtualSlot08();
			virtual void VirtualSlot09();
			virtual void VirtualSlot10();
			virtual void VirtualSlot11();
			virtual void VirtualSlot12();
			virtual void VirtualSlot13();
			virtual void VirtualSlot14();
			virtual void VirtualSlot15();
			virtual void VirtualSlot16();
			virtual void VirtualSlot17();
			virtual void VirtualSlot18();
			virtual void VirtualSlot19();
			virtual void VirtualSlot20();
			virtual void VirtualSlot21();
			virtual void VirtualSlot22();
			virtual void VirtualSlot23();
			virtual void VirtualSlot24();
			virtual void VirtualSlot25();
			virtual void VirtualSlot26();
			virtual void VirtualSlot27();
			virtual void VirtualSlot28();
			virtual void VirtualSlot29();
			virtual void VirtualSlot30();
			virtual void VirtualSlot31();
			virtual void VirtualSlot32(WeakStack_Entry* obj);
			virtual void VirtualSlot33();
			virtual void VirtualSlot34();
			virtual void VirtualSlot35();
			virtual void VirtualSlot36();
			virtual void VirtualSlot37();
			virtual void VirtualSlot38();
			virtual void VirtualSlot39();
			virtual void VirtualSlot40();
			virtual void VirtualSlot41();
			virtual void VirtualSlot42();
			virtual void VirtualSlot43();
			virtual void VirtualSlot44();
			virtual void VirtualSlot45();
			virtual void VirtualSlot46();
			virtual void VirtualSlot47();
			virtual void VirtualSlot48();
			virtual void VirtualSlot49();
			virtual void VirtualSlot50();
			virtual void VirtualSlot51();
			virtual void VirtualSlot52();
			virtual void VirtualSlot53();
			virtual void VirtualSlot54();
			virtual void VirtualSlot55();
			virtual void VirtualSlot56();
			virtual void VirtualSlot57();
			virtual void VirtualSlot58();
			virtual void VirtualSlot59();
			virtual void VirtualSlot60();
			virtual void VirtualSlot61();
			virtual void VirtualSlot62();
			virtual void VirtualSlot63();
			virtual void VirtualSlot64();
			virtual void VirtualSlot65();
			virtual void VirtualSlot66();
			virtual void VirtualSlot67();
			virtual void VirtualSlot68();
			virtual void VirtualSlot69();
			virtual void VirtualSlot70(WeakStack_Entry* obj);
			virtual void VirtualSlot71();
			virtual void VirtualSlot72();
			virtual void VirtualSlot73();
			virtual void VirtualSlot74();
			virtual void VirtualSlot75();
			virtual void VirtualSlot76();
			virtual void VirtualSlot77();
			virtual void VirtualSlot78();
			virtual void VirtualSlot79();
			virtual void VirtualSlot80();
			virtual void VirtualSlot81();
			virtual void VirtualSlot82();
			virtual void VirtualSlot83();
			virtual void VirtualSlot84();
			virtual void VirtualSlot85();
			virtual void VirtualSlot86();
			virtual void VirtualSlot87();
			virtual void VirtualSlot88();
			virtual void VirtualSlot89();
			virtual void VirtualSlot90();
			virtual void VirtualSlot91();
			virtual void VirtualSlot92();
			virtual void VirtualSlot93();
			virtual void VirtualSlot94();
			virtual void VirtualSlot95();
			virtual void VirtualSlot96();
			virtual void VirtualSlot97();
			virtual void VirtualSlot98();
			virtual void VirtualSlot99();
			virtual void VirtualSlot100();
			virtual void VirtualSlot101();
			virtual void VirtualSlot102();
			virtual void VirtualSlot103();
			virtual void VirtualSlot104();
			virtual void VirtualSlot105();
			virtual void VirtualSlot106();
			virtual void VirtualSlot107();
			virtual void VirtualSlot108();
			virtual void VirtualSlot109(WeakStack_Entry* obj);
			virtual void VirtualSlot110();
			virtual void VirtualSlot111();
			virtual void VirtualSlot112();
			virtual void VirtualSlot113();
			virtual void VirtualSlot114();
			virtual void VirtualSlot115();
			virtual void VirtualSlot116();
			virtual void VirtualSlot117();
			virtual void VirtualSlot118();
			virtual void VirtualSlot119();
			virtual void VirtualSlot120();
			virtual void VirtualSlot121();
			virtual void VirtualSlot122();
			virtual void VirtualSlot123();
			virtual void VirtualSlot124();
			virtual void VirtualSlot125();
			virtual void VirtualSlot126();
			virtual void VirtualSlot127();
			virtual void VirtualSlot128();
			virtual void VirtualSlot129();
			virtual void VirtualSlot130();
			virtual void VirtualSlot131();
			virtual void VirtualSlot132();
			virtual void VirtualSlot133();
			virtual void VirtualSlot134();
			virtual void VirtualSlot135();
			virtual void VirtualSlot136();
			virtual void VirtualSlot137();
			virtual void VirtualSlot138();
			virtual void VirtualSlot139();
			virtual void VirtualSlot140();
			virtual void VirtualSlot141();
			virtual void VirtualSlot142();
			virtual void VirtualSlot143();
			virtual void VirtualSlot144();
			virtual void VirtualSlot145();
			virtual void VirtualSlot146();
			virtual void VirtualSlot147();
			virtual void VirtualSlot148(WeakStack_Entry* obj);

			template <class T>
			void visit_item(T* obj);

		protected:
			void addToVisitedList(const void* p);

			bool isVisited(const void* p)
			{
				if (!visited)
					return false;
				if (p < visited->m_key && visited->m_left)
					return visited->m_left->contains(p);
				if (p > visited->m_key && visited->m_right)
					return visited->m_right->contains(p);
				return p == visited->m_key;
			}

			Node* visited;           // 08
			lua_State* m_state;      // 10
		};

		template <class T>
		void Visitor::visit_item(T* obj)
		{
			VirtualSlot70(obj);
			if (obj && !isVisited(obj))
			{
				addToVisitedList(obj);
				VirtualSlot109(obj);
				VirtualSlot32(obj);
				VirtualSlot148(obj);
			}
		}

		template void Visitor::visit_item<WeakStack_Entry>(WeakStack_Entry* obj);
	}
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_WeakStack_Entry

// @f4 0x141a47300
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_cclosure {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a47300
        template void Visitor::visit_item<cclosure>(cclosure* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_cclosure

// @f4 0x141a473b0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a473b0
        template void Visitor::visit_item<lua_State>(lua_State* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_lua_State

// @f4 0x141a47460
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_CallStack {
struct Object;

struct Object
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
    virtual void vf17(void*);
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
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
    virtual void vf56(void*);
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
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
    virtual void vf95(void*);
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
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
    virtual void vf134(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_CallStack(Object* apArg1, void* apArg2)
{
    apArg1->vf56(apArg2);
    apArg1->vf95(apArg2);
    apArg1->vf17(apArg2);
    apArg1->vf134(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_CallStack

// @f4 0x141a474c0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector {
struct Object;

struct Object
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
    virtual void vf23();
    virtual void vf24();
    virtual void vf25(void*);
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
    virtual void vf62();
    virtual void vf63();
    virtual void vf64(void*);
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
    virtual void vf101();
    virtual void vf102();
    virtual void vf103(void*);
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
    virtual void vf140();
    virtual void vf141();
    virtual void vf142(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector(Object* apArg1, void* apArg2)
{
    apArg1->vf64(apArg2);
    apArg1->vf103(apArg2);
    apArg1->vf25(apArg2);
    apArg1->vf142(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_GarbageCollector

// @f4 0x141a47520
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString {
namespace hkbInternal {

struct lua_State;

namespace hks {

class GenericChunkHeader {
public:
    uint64_t m_flags;
};

class InternString : public GenericChunkHeader {
public:
    uint64_t m_lengthbits;  // 08
    unsigned int m_hash;    // 10
    char m_data[30];        // 14
};

class Visitor {
public:
    // Binary tree of already visited objects, ordered by address.
    class Node {
    public:
        bool contains(const void* object);

        // The root test written out; the children are searched by the out-of-line contains.
        bool ContainsFromRoot(const void* object)
        {
            if (object < key && left) {
                return left->contains(object);
            }
            if (object > key && right) {
                return right->contains(object);
            }
            return object == key;
        }

        const void* key;  // 00
        Node* left;       // 08
        Node* right;      // 10
    };

    virtual void reset();
protected:
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void visit_children(InternString* obj);
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void target(InternString* obj);
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void pre(InternString* obj);
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void post(InternString* obj);

    template <class T> void visit_item(T* obj);
    void addToVisitedList(const void* object);

    Node* visited;        // 08
    lua_State* m_state;   // 10
};

// src: PC_PDB_2019 0x141a47520
template <>
void Visitor::visit_item<InternString>(InternString* obj)
{
    target(obj);
    if (!obj) {
        return;
    }
    if (visited && visited->ContainsFromRoot(obj)) {
        return;
    }
    addToVisitedList(obj);
    pre(obj);
    visit_children(obj);
    post(obj);
}

}
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_InternString

// @f4 0x141a475d0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a475d0
        template void Visitor::visit_item<LuaPlus::LuaObject>(LuaPlus::LuaObject* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_LuaPlus_LuaObject

// @f4 0x141a47680
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_MemoryManager {
struct Object;

struct Object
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
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26(void*);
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
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65(void*);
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
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104(void*);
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
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143(void*);
};


void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_MemoryManager(Object* apArg1, void* apArg2)
{
    apArg1->vf65(apArg2);
    apArg1->vf104(apArg2);
    apArg1->vf26(apArg2);
    apArg1->vf143(apArg2);
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_MemoryManager

// @f4 0x141a476e0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StringTable {
typedef void (*Callback0V)(void);
typedef void (*Callback2V)(uint64_t, uint64_t);

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StringTable(int64_t *argument1,uint64_t argument2)
{
  ((Callback0V)(*(uint64_t *)(*argument1 + 0x1e8)))();
  ((Callback2V)(*(uint64_t *)(*argument1 + 800)))((uint64_t)(argument1), (uint64_t)(argument2));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0xb0)))((uint64_t)(argument1), (uint64_t)(argument2));
                     ((Callback2V)(*(uint64_t *)(*argument1 + 0x458)))((uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StringTable

// @f4 0x141a47740
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructInst {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a47740
        template void Visitor::visit_item<StructInst>(StructInst* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructInst

// @f4 0x141a477f0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructProto {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A(__int64);
};
typedef void (*Callback)(__int64, __int64);

void hkbInternal_hks_Visitor_addToVisitedList(__int64, __int64);
unsigned char hkbInternal_hks_Visitor_Node_contains(__int64, __int64);

void hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructProto(__int64 obj, __int64 value)
{
    __int64 value2;
    __int64 ptr;
    __int64 value3;
    __int64 value4;
    unsigned char flag;
    __int64 value5;
    ((VObject*)obj)->Unk_2A((__int64)&value);
    value2 = value;
    if (value2 != 0) {
        ptr = *(__int64*)((char*)obj + 8);
        if (ptr != 0) {
            value3 = *(__int64*)ptr;
            if ((unsigned __int64)value2 < (unsigned __int64)value3) {
                value4 = *(__int64*)((char*)ptr + 8);
                if (value4 != 0) {
                    flag = hkbInternal_hks_Visitor_Node_contains(value4, value2);
                    goto done;
                }
            }
            if ((unsigned __int64)value2 > (unsigned __int64)value3) {
                value5 = *(__int64*)((char*)ptr + 0x10);
                if (value5 != 0) {
                    flag = hkbInternal_hks_Visitor_Node_contains(value5, value2);
                    goto done;
                }
            }
            flag = value2 == value3;
            done:
            if (flag != 0) goto done2;
        }
        hkbInternal_hks_Visitor_addToVisitedList(obj, value2);
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x288))(obj, (__int64)&value);
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x18))(obj, (__int64)&value);
        ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x3c0))(obj, (__int64)&value);
    }
    done2:
    return;
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_StructProto

// @f4 0x141a478b0
namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UpValue {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a478b0
        template void Visitor::visit_item<UpValue>(UpValue* item);
    }
}
}   // namespace ns_hkbInternal_hks_Visitor_visit_item_hkbInternal_hks_UpValue

// @f4 0x141a48430
namespace ns_hkbInternal_LuaPlus_LuaFunction_void_ctor {
void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(void*);

void* hkbInternal_LuaPlus_LuaFunction_void_ctor(void* apArg1)
{
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(apArg1);
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaFunction_void_ctor

// @f4 0x141a48490
namespace ns_hkbInternal_LuaPlus_SimpleList_CNode_ctor {
// addr: 0x141a48490
// src: reasoned name -- constructor copying a pair of LuaObject members

void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(void* destination, const void* source);

struct LuaObject141a48490
{
    uint64_t data[5];

    LuaObject141a48490(const LuaObject141a48490& src) { hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(this, &src); }
};

struct Pair
{
    LuaObject141a48490 first;
    LuaObject141a48490 second;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    Pair pair;

    Object(const Pair& other);
};

Object::Object(const Pair& other)
    : pair(other)
{
}
}   // namespace ns_hkbInternal_LuaPlus_SimpleList_CNode_ctor

// @f4 0x141a484f0
namespace ns_hkbInternal_hks_CompilerFuncObject_ctor {
namespace hkbInternal {

struct lua_State;

struct HksCompilerSettings {
    size_t getStripSize() const;
};

namespace hks {

typedef const char* (*ReaderFunction)(lua_State*, void*, unsigned __int64*);

class LookaheadReader {
public:
    lua_State* m_state;
    ReaderFunction m_reader;
    void* m_userData;
    int m_read;
    const char* m_lastReadData;
    unsigned __int64 m_lastReadSize;

    static const char* reader(lua_State*, void*, unsigned __int64*);
};

struct CompilerFuncArg {
    const HksCompilerSettings* m_options;
    ReaderFunction m_reader;
    void* m_readerData;
    const char* m_chunkName;
};

class CompilerStateInterface {
public:
    virtual void signalError(const char*) = 0;
};

class CompilerReader {
public:
    unsigned __int64 m_data[6];

    CompilerReader(lua_State*, ReaderFunction, void*);
};

struct SimpleCompilerState : CompilerStateInterface {
    SimpleCompilerState(lua_State* s) : m_state(s), m_lexer(nullptr), m_lastLine(0) {}

    void signalError(const char*) override;

    lua_State* m_state;
    void* m_lexer;
    unsigned __int64 m_lastLine;
};

class CompilerLexer {
public:
    CompilerLexer(lua_State*, CompilerReader, const char*, CompilerStateInterface*);

    unsigned __int64 m_data[19];
};

class CompilerParseAcceptor {
};

struct CodeGenerator : CompilerParseAcceptor {
    CodeGenerator(lua_State*, CompilerStateInterface*, const HksCompilerSettings&);

    unsigned __int64 m_data[4708];
};

struct Preprocessor : CompilerParseAcceptor {
    Preprocessor(lua_State*, CompilerParseAcceptor*, const HksCompilerSettings*, CompilerStateInterface*);

    unsigned __int64 m_data[833];
};

struct Parser {
    Parser(lua_State*, CompilerLexer*, CompilerParseAcceptor*, CompilerStateInterface*);

    unsigned __int64 m_data[7];
};

class CompilerFuncObject {
public:
    CompilerFuncObject(lua_State* s, LookaheadReader& lookahead, CompilerFuncArg* p);

    CompilerReader m_reader;
    SimpleCompilerState m_compilerState;
    CompilerLexer m_lexer;
    CodeGenerator m_generator;
    Preprocessor m_preprocessor;
    CompilerParseAcceptor* m_acceptor;
    Parser m_parser;
};

// src: PC_PDB_2019 0x141a484f0
CompilerFuncObject::CompilerFuncObject(lua_State* s, LookaheadReader& lookahead, CompilerFuncArg* p)
    : m_reader(s, LookaheadReader::reader, &lookahead),
      m_compilerState(s),
      m_lexer(s, m_reader, p->m_chunkName, &m_compilerState),
      m_generator(s, &m_compilerState, *p->m_options),
      m_preprocessor(s, &m_generator, p->m_options, &m_compilerState),
      m_acceptor(p->m_options->getStripSize() ? static_cast<CompilerParseAcceptor*>(&m_preprocessor) : static_cast<CompilerParseAcceptor*>(&m_generator)),
      m_parser(s, &m_lexer, m_acceptor, &m_compilerState) {
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_CompilerFuncObject_ctor

// @f4 0x141a48670
namespace ns_hkbInternal_hks_CompilerToken_ctor {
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
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x1a8];
    unsigned char m1a8; // +0x1a8
};

void* hkbInternal_hks_StringTable_internPinned(void*, void*, void*, void*);
void* hkbInternal_hks_HksCharacterBuffer_getBuffer(void*);
void* hkbInternal_hks_HksCharacterBuffer_getDataLen(void*, void*, int, void*);

void* hkbInternal_hks_CompilerToken_ctor(Object* apArg1, Object2* apArg2, int apArg3, void* apArg4)
{
    apArg1->m0 = apArg3;
    void* result = hkbInternal_hks_HksCharacterBuffer_getDataLen(apArg4, apArg2, apArg3, apArg4);
    void* result2 = hkbInternal_hks_HksCharacterBuffer_getBuffer(apArg4);
    void* result3 = hkbInternal_hks_StringTable_internPinned(&apArg2->m10->m1a8, apArg2, result2, result);
    apArg1->m8 = result3;
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CompilerToken_ctor

// @f4 0x141a48760
namespace ns_hkbInternal_hks_DebugInstance_restorePC_ctor {
extern uint64_t hkbInternal_hks_CallStack_getPC(uint64_t, uint64_t, uint64_t);

int64_t * hkbInternal_hks_DebugInstance_restorePC_ctor(int64_t *argument1,int64_t argument2)
{
  uint32_t value1;
  int64_t value2;

  *argument1 = argument2;
  value1 = (uint32_t)((*(int64_t *)(argument2 + 0x28) - *(int64_t *)(argument2 + 0x18)) / 0x18);
  *(uint32_t *)(argument1 + 1) = value1;
  value2 = hkbInternal_hks_CallStack_getPC((uint64_t)(argument2 + 0x18), (uint64_t)(argument2), (uint64_t)(value1));
  argument1[2] = value2;
  return argument1;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_restorePC_ctor

// @f4 0x141a487c0
namespace ns_hkbInternal_hks_Debugger_manageEntryPC_ctor {
namespace hkbInternal {
struct hksInstruction;
struct lua_State;
namespace hks {
class CallStack;
}
}
uint8_t * hkbInternal_hks_Debugger_manageEntryPC_ctor(uint8_t *self,uint8_t *a1,uint8_t *a2);
namespace hkbInternal {
namespace hks {
class CallStack {
public:
    hkbInternal::hksInstruction const * getPC(hkbInternal::lua_State *, int) const;
};
}
}

uint8_t * hkbInternal_hks_Debugger_manageEntryPC_ctor(uint8_t *self,uint8_t *a1,uint8_t *a2)
{
    int v1;
    uint8_t *v2;

    v2 = (uint8_t *)0x0;
    if (*(int64_t *)(a1 + 8) == 0) {
        *(uint8_t **)self = a1;
        v1 = (int)((*(int64_t *)(a2 + 0x28) - *(int64_t *)(a2 + 0x18)) / 0x18);
        if (v1 >= 0) {
            v2 = ((uint8_t *)(((hkbInternal::hks::CallStack *)((uint8_t *)(a2 + 0x18)))->getPC((hkbInternal::lua_State *)(a2), v1)));
        }
        *(uint8_t **)(a1 + 8) = (v2 == (uint8_t *)0x0 ? (uint8_t *)0xffffffffffffffff : v2);
        return self;
    }
    *(uint64_t *)self = 0;
    return self;
}
}   // namespace ns_hkbInternal_hks_Debugger_manageEntryPC_ctor

// @f4 0x141a489d0
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor {
namespace hkbInternal {

struct lua_State;

namespace hks {

// Chunked vector with its first chunk stored inline (layout modelled from the
// constructor; field names are descriptive).
template <class T, int N, int M>
class HksDynamicVector
{
public:
    struct Chunk
    {
        Chunk() : m_begin(m_data), m_next(0), m_prev(0) {}

        T m_data[N];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    HksDynamicVector(lua_State* s)
        : m_state(s), m_firstChunk(), m_numChunks(0), m_bufferCurrentPlace(0), m_used(0), m_chunkSize(0)
    {
        m_headChunk = &m_firstChunk;
        m_currentChunk = &m_firstChunk;
        m_bufferCurrentPlace = m_currentChunk->m_begin;
        m_chunkSize = N;
    }

    lua_State* m_state;                 // 0x00
    Chunk m_firstChunk;                 // 0x08
    Chunk* m_headChunk;
    Chunk* m_currentChunk;
    size_t m_numChunks;
    T* m_bufferCurrentPlace;
    unsigned int m_used;
    unsigned int m_chunkSize;
};

class CodeGenerator
{
public:
    class FunctionGenerationState
    {
    public:
        class TypeInfo
        {
        public:
            int m_type;
            int pad04;
            const void* m_proto;
            int m_flag;
            int pad14;
        };

        class ExpListEntry
        {
        public:
            ExpListEntry(lua_State* s);

            HksDynamicVector<TypeInfo, 4, 2> m_listTyping;          // 0x00
            int m_hasTypeConstraints;                               // 0xa8
            HksDynamicVector<TypeInfo, 4, 2> m_typeConstraints;     // 0xb0
        };
    };
};

// src: PC_PDB_2019 0x141a489d0
CodeGenerator::FunctionGenerationState::ExpListEntry::ExpListEntry(lua_State* s)
    : m_listTyping(s), m_hasTypeConstraints(0), m_typeConstraints(s)
{
}

}
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_ctor

// @f4 0x141a48a80
namespace ns_hkbInternal_hks_FrequencyProfiler_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern unsigned char hkbInternal_hks_FrequencyProfiler_vftable[];

Object* hkbInternal_hks_FrequencyProfiler_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = 0;
    apArg1->m0 = hkbInternal_hks_FrequencyProfiler_vftable;
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_ctor

// @f4 0x141a48aa0
namespace ns_hkbInternal_hks_GettableProfiler_ctor {
namespace hkbInternal {
namespace hks {

class IProfiler {
public:
    IProfiler(const char* name) : m_opcodeName(name) {}
    virtual ~IProfiler() {}
    const char* m_opcodeName;
};

class GettableProfiler : public IProfiler {
public:
    struct NodeC {
        uint64_t m_freq[14];
    };
    struct NodeB {
        NodeC* m_children[14];
        uint64_t m_mtFreq[14];
    };
    GettableProfiler(const char* name);
    virtual ~GettableProfiler() {}
    NodeB m_operandTypeFreq;
};

GettableProfiler::GettableProfiler(const char* name)
    : IProfiler(name)
{
    NodeB* operands = &m_operandTypeFreq;
    for (int i = 0; i < 14; ++i) {
        operands->m_children[i] = nullptr;
        operands->m_mtFreq[i] = 0;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_ctor

// @f4 0x141a48ae0
namespace ns_hkbInternal_hks_HksOpcodeDesc_ctor {
struct Params
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
};

Params* hkbInternal_hks_HksOpcodeDesc_ctor(Params* out, uint32_t a, uint32_t b, uint32_t c,
                                uint32_t d, uint32_t e, uint64_t f, uint32_t g,
                                uint32_t h, uint32_t i)
{
    out->unk00 = a;
    out->unk04 = b;
    out->unk0c = d;
    out->unk08 = c;
    out->unk10 = e;
    out->unk18 = f;
    out->unk20 = g;
    out->unk24 = h;
    out->unk28 = i;
    return out;
}
}   // namespace ns_hkbInternal_hks_HksOpcodeDesc_ctor

// @f4 0x141a48b20
namespace ns_hkbInternal_hks_IProfiler_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char hkbInternal_hks_IProfiler_vftable[];

Object* hkbInternal_hks_IProfiler_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m0 = hkbInternal_hks_IProfiler_vftable;
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_IProfiler_ctor

// @f4 0x141a48b40
namespace ns_hkbInternal_hks_InternString_ctor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned char m14; // +0x14
};

void hkbInternal_hkss_stringCopy(void*, int, void*, void*);

Object* hkbInternal_hks_InternString_ctor(Object* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    apArg1->m8 = apArg2;
    apArg1->m10 = apArg3;
    hkbInternal_hkss_stringCopy(&apArg1->m14, 0x1e, apArg4, apArg4);
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_InternString_ctor

// @f4 0x141a48b70
namespace ns_hkbInternal_LuaPlus_KeyValue_ctor {
struct Object
{
    uint8_t unk00[0x28];
    uint8_t unk28[0x28];
};

void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(void* dest, void* src);

Object* hkbInternal_LuaPlus_KeyValue_ctor(Object* dest, Object* src)
{
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(dest, src);
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(dest->unk28, src->unk28);
    return dest;
}
}   // namespace ns_hkbInternal_LuaPlus_KeyValue_ctor

// @f4 0x141a48c50
namespace ns_hkbInternal_LuaPlus_LuaTableIterator_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    unsigned char m78; // +0x78
};

void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState(void*, void*);
void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(void*, void*);
void hkbInternal_LuaPlus_LuaObject_AssignNil(void*, void*);
void hkbInternal_LuaPlus_LuaTableIterator_Next(void*);

void* hkbInternal_LuaPlus_LuaTableIterator_ctor(Object2* apArg1, Object* apArg2)
{
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaObject(apArg1, apArg2);
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState(&apArg1->m28, apArg2->m0);
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaState(&apArg1->m50, apArg2->m0);
    void* value = apArg1->m0;
    apArg1->m78 = 0;
    hkbInternal_LuaPlus_LuaObject_AssignNil(&apArg1->m28, value);
    hkbInternal_LuaPlus_LuaTableIterator_Next(apArg1);
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaTableIterator_ctor

// @f4 0x141a4a020
namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_10 {
void hkbInternal_hks_MemoryManager_release(__int64, __int64, int, int);

void hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_10(__int64 a0)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned int v1012;
    __int64 v1013;
    unsigned int v1014;
    v1003 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)((__int64)(a0)) + 176) != (__int64)0) {
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 160));
        v1005 = (__int64)(*(__int64*)((char*)(v1004) + 128));
        if (v1005 != (__int64)0) {
            L141a4a050:;
            v1006 = (__int64)(*(__int64*)((char*)(v1004) + 128));
            v1007 = (__int64)(v1006 + (__int64)112);
            if (v1005 == v1007) {
                v1004 = (__int64)(*(__int64*)((char*)(v1004) + 136));
                if (v1004 != (__int64)0) {
                    v1005 = (__int64)(*(__int64*)((char*)(v1004) + 128));
                    goto L141a4a07f;
                }
                std::atomic_signal_fence(std::memory_order_seq_cst);
                v1005 = (unsigned int)((unsigned int)0);
                v1004 = (unsigned int)((unsigned int)0);
                goto L141a4a07f;
            }
            v1005 = (__int64)(v1005 + (__int64)16);
            L141a4a07f:;
            if (v1005 != (__int64)*(__int64*)((char*)(v1003) + 184)) {
                if (v1005 != (__int64)0) goto L141a4a050;
            }
        }
    }
    v1008 = (__int64)(*(__int64*)((char*)(v1003) + 160));
    v1009 = (__int64)(*(__int64*)((char*)(v1008) + 136));
    if (v1009 != (__int64)0) {
        do {
            v1010 = (__int64)(*(__int64*)((char*)(v1003)));
            v1011 = (__int64)(*(__int64*)((char*)(v1009) + 136));
            v1012 = (unsigned int)((int)33);
            v1013 = (__int64)(*(__int64*)((char*)(v1010) + 16));
            v1014 = (unsigned int)(v1012 + (unsigned int)119);
            hkbInternal_hks_MemoryManager_release((__int64)(v1013), (__int64)(v1009), (int)((int)(v1014)), (int)((int)(v1012)));
            v1009 = (__int64)(v1011);
        } while (v1011 != (__int64)0);
    }
    return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicDestructVector_dtor_hkbScriptInternal_10

// @f4 0x141a4a0e0
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_short_16_2_dtor {
// src: PC_PDB_2019 0x141a4a0e0

namespace hkbInternal
{

namespace hks
{

// The allocator type the script vectors are handed back with.
enum AllocTypes
{
    ALLOC_TYPE_VECTOR_NODE = 0x21
};

class MemoryManager
{
public:
    void release(void* pMemory, size_t uiSize, AllocTypes eType);
};

}

// The script VM state. Its memory manager is the allocator every script object is freed through.
class lua_State
{
public:
    void* m_unk00;                        // 0x00
    void* m_unk08;                        // 0x08
    hks::MemoryManager* m_memoryManager;  // 0x10
};

namespace hks
{

// A vector that keeps its first elements in the object and grows through a chain of heap nodes.
template <typename T, int STACK_SIZE, int GROWTH>
class HksDynamicVector
{
public:
    // One link of the growth chain: an element block and the next link.
    struct Node
    {
        T* m_bufferCurrentPlace;     // 0x00
        T* m_bufferNextPlace;        // 0x08
        unsigned int m_size;         // 0x10
        unsigned int m_storageSize;  // 0x14
        void* m_unk18;               // 0x18
        void* m_unk20;               // 0x20
        Node* m_next;                // 0x28
        T m_stackBuffer[4];          // 0x30
    };

    ~HksDynamicVector();

    lua_State* m_state;         // 0x00
    Node m_stackNode;           // 0x08
    Node* m_firstNode;          // 0x40
    Node* m_currentNode;        // 0x48
    T* m_bufferCurrentPlace;    // 0x50
    T* m_bufferNextPlace;       // 0x58
    unsigned int m_size;        // 0x60
    unsigned int m_storageSize; // 0x64
};

// The growth nodes after the head were taken from the memory manager; the head node is not given
// back here, so the destructor starts at m_firstNode->m_next and walks the chain.
template <typename T, int STACK_SIZE, int GROWTH>
HksDynamicVector<T, STACK_SIZE, GROWTH>::~HksDynamicVector()
{
    Node* pNode = m_firstNode->m_next;
    while (pNode)
    {
        Node* pNext = pNode->m_next;
        m_state->m_memoryManager->release(pNode, sizeof(Node), ALLOC_TYPE_VECTOR_NODE);
        pNode = pNext;
    }
}

template class HksDynamicVector<unsigned short, 16, 2>;

}

}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_short_16_2_dtor

// @f4 0x141a4a130
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_dtor {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_dtor(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x84] + 0x408);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x408);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x418), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_dtor

// @f4 0x141a4a1a0
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_dtor {
struct Node_141a4a1a0
{
    uint8_t unk00[0x48];
    Node_141a4a1a0* next;
};

struct Owner
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root
{
    Owner* unk00;
    uint8_t unk08[0x58];
    Node_141a4a1a0* unk60;
};

void hkbInternal_hks_MemoryManager_release(void* target, Node_141a4a1a0* node, uint32_t arg3, uint32_t arg4);

void hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_dtor(Root* root)
{
    Node_141a4a1a0* node = root->unk60->next;
    if (node == 0)
        return;
    do
    {
        Node_141a4a1a0* next = node->next;
        hkbInternal_hks_MemoryManager_release(root->unk00->unk10, node, 0x58, 0x21);
        node = next;
    } while (node != 0);
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_dtor

// @f4 0x141a4a1f0
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0xc4] + 0x608);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x608);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x618), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal

// @f4 0x141a4a260
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_dtor {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_dtor(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x44] + 0x208);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x208);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x218), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_dtor

// @f4 0x141a4a2d0
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_2 {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_2(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x24] + 0x108);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x108);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x118), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_2

// @f4 0x141a4a340
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_3 {
struct Node_141a4a1a0;

struct Node_141a4a340
{
    uint8_t unk00[0x48];
    Node_141a4a340* next;
};

struct Owner
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root
{
    Owner* unk00;
    uint8_t unk08[0x58];
    Node_141a4a340* unk60;
};
void hkbInternal_hks_MemoryManager_release(void*,Node_141a4a1a0*,uint32_t,uint32_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_3(Root* root)
{
    Node_141a4a340* node = root->unk60->next;
    if (node == 0)
        return;
    do
    {
        Node_141a4a340* next = node->next;
        hkbInternal_hks_MemoryManager_release(root->unk00->unk10, (Node_141a4a1a0*)node, 0x58, 0x21);
        node = next;
    } while (node != 0);
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_3

// @f4 0x141a4a390
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_4 {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_4(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x330] + 0x1968);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x1968);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x1978), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_4

// @f4 0x141a4a400
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hksInstruction_256_2_dtor {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_hkbInternal_hksInstruction_256_2_dtor(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x84] + 0x408);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x408);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x418), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hksInstruction_256_2_dtor

// @f4 0x141a4a470
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_5 {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_5(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x24] + 0x108);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x108);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x118), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_5

// @f4 0x141a4a4e0
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_6 {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_6(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x8c] + 0x448);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x448);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x458), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_6

// @f4 0x141a4a550
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_7 {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_7(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x3c] + 0x1c8);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x1c8);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x1d8), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_7

// @f4 0x141a4a5c0
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_8 {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_8(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x74] + 0x388);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x388);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x398), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_8

// @f4 0x141a4a630
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_9 {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_9(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0xb0] + 0x568);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x568);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x578), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_9

// @f4 0x141a4a6a0
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_10 {
namespace hkbInternal {
namespace hks {
enum AllocTypes { kAllocCodeGen = 0x21 };
class MemoryManager {
public:
    void release(void* p, size_t size, AllocTypes type);
};
}
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    hks::MemoryManager* m_memory;   // 10
};
namespace hks {
class CodeGenerator { public: class FunctionGenerationState { public: uint8_t data[0x1e12]; }; };
template <class T, int N, int M>
class HksDynamicVector {
public:
    struct Block {
        uint8_t m_data[0x7848];
        Block* m_next;     // 7848
        uint64_t m_count;  // 7850
    };
    ~HksDynamicVector();
    lua_State* m_state;    // 00
    Block m_first;         // 08
    Block* m_head;         // 7860
};
}
}

using namespace hkbInternal::hks;
typedef HksDynamicVector<CodeGenerator::FunctionGenerationState, 4, 4> FGSVector;

// src: PC_PDB_2019 0x141a4a6a0
template <>
FGSVector::~HksDynamicVector() {
    Block* pBlock = m_head->m_next;
    while (pBlock) {
        Block* pNext = pBlock->m_next;
        m_state->m_memory->release(pBlock, sizeof(Block), kAllocCodeGen);
        pBlock = pNext;
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_10

// @f4 0x141a4a710
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_11 {
namespace hkbInternal {
namespace hks {
enum AllocTypes { kAllocCodeGen = 0x21 };
class MemoryManager {
public:
    void release(void* p, size_t size, AllocTypes type);
};
}
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    hks::MemoryManager* m_memory;   // 10
};
namespace hks {
class CodeGenerator { public: class LoopState { public: uint8_t data[0x1a]; }; };
template <class T, int N, int M>
class HksDynamicVector {
public:
    struct Block {
        uint8_t m_data[0x68];
        Block* m_next;     // 68
        uint64_t m_count;  // 70
    };
    ~HksDynamicVector();
    lua_State* m_state;    // 00
    Block m_first;         // 08
    Block* m_head;         // 80
};
}
}

using namespace hkbInternal::hks;
typedef HksDynamicVector<CodeGenerator::LoopState, 4, 2> FGSVector;

// src: PC_PDB_2019 0x141a4a710
template <>
FGSVector::~HksDynamicVector() {
    Block* pBlock = m_head->m_next;
    while (pBlock) {
        Block* pNext = pBlock->m_next;
        m_state->m_memory->release(pBlock, sizeof(Block), kAllocCodeGen);
        pBlock = pNext;
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_11

// @f4 0x141a4a760
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_12 {
// src: PC_PDB_2019 0x141a4a760
namespace hkbInternal {
namespace hks {
enum AllocTypes { AT_Dummy };
struct MemoryManager { void release(void* p, unsigned long long size, AllocTypes t); };
}
struct lua_State { char pad[0x10]; hks::MemoryManager* m_global; };
namespace hks {
struct Node { char pad[0x68]; Node* next; };
struct Vec {
  lua_State* m_state;
  char pad[0x78];
  Node* m_firstNode;
};
void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_10(Vec* self)
{
  Node* n = self->m_firstNode->next;
  while (n) {
    Node* next = n->next;
    self->m_state->m_global->release(n, 0x78, (AllocTypes)0x21);
    n = next;
  }
}
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_12

// @f4 0x141a4a7b0
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_13 {
extern void hkbInternal_hks_MemoryManager_release(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_11(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value2 = *(int64_t *)(argument1[0x34] + 0x188);
  while (value2 != 0) {
    value1 = *(int64_t *)(value2 + 0x188);
    hkbInternal_hks_MemoryManager_release((uint64_t)(*(uint64_t *)(*argument1 + 0x10)), (uint64_t)(value2), (uint64_t)(0x198), (uint64_t)(0x21));
    value2 = value1;
  }
  return;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_13

// @f4 0x141a4a820
namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_14 {
struct Node_141a4a1a0;

struct Node_141a4a820
{
    uint8_t unk00[0x88];
    Node_141a4a820* next;
};

struct Owner
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Root
{
    uint8_t unk00[0xA0];
    Node_141a4a820* unkA0;
};
void hkbInternal_hks_MemoryManager_release(void*,Node_141a4a1a0*,uint32_t,uint32_t);

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_12(Root* root)
{
    Node_141a4a820* node = root->unkA0->next;
    while (node != 0)
    {
        void* target = (*(Owner**)root)->unk10;
        Node_141a4a820* next = node->next;
        int r9d = 0x21;
        int r8d = r9d + 0x77;
        hkbInternal_hks_MemoryManager_release(target, (Node_141a4a1a0*)node, r8d, r9d);
        node = next;
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal_14

// @f4 0x141a4a940
namespace ns_hkbInternal_hks_CompilerFuncObject_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x20];
    unsigned char m58; // +0x58
    uint8_t pad59[0x8f];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x931f];
    unsigned char m9408; // +0x9408
};

extern unsigned char hkbInternal_hks_CompilerStateInterface_vftable[];
void hkbInternal_hks_HksCharacterBuffer_dtor(void*);
void hkbInternal_hks_CodeGenerator_dtor(void*);
void hkbInternal_hks_Preprocessor_dtor(void*);

void* hkbInternal_hks_CompilerFuncObject_dtor(Object* apArg1)
{
    hkbInternal_hks_Preprocessor_dtor(&apArg1->m9408);
    hkbInternal_hks_CodeGenerator_dtor(&apArg1->me8);
    hkbInternal_hks_HksCharacterBuffer_dtor(&apArg1->m58);
    apArg1->m30 = hkbInternal_hks_CompilerStateInterface_vftable;
    return hkbInternal_hks_CompilerStateInterface_vftable;
}
}   // namespace ns_hkbInternal_hks_CompilerFuncObject_dtor

// @f4 0x141a4a9e0
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ExpListEntry;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct ExpListEntry
{
    ~ExpListEntry();
    Object7* m0; // +0x0
    uint8_t pad8[0x78];
    Object5* m80; // +0x80
    uint8_t pad88[0x28];
    Object4* mb0; // +0xb0
    uint8_t padb8[0x78];
    Object2* m130; // +0x130
};

struct Object2
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object3
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

struct Object5
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object6
{
    uint8_t pad0[0x68];
    void* m68; // +0x68
};

struct Object7
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_MemoryManager_release(void*, void*, int, int);

// src: PC_PDB_2019 0x141a4a9e0
ExpListEntry::~ExpListEntry()
{
    if (this->m130->m68 != 0)
    {
        void* value2 = this->m130->m68;
        Object3* cur = (Object3*)value2;
        void* value4;
        do
        {
            value4 = cur->m68;
            hkbInternal_hks_MemoryManager_release(this->mb0->m10, cur, 0x21 + 0x57, 0x21);
            cur = (Object3*)value4;
        } while (cur != 0);
    }
    if (this->m80->m68 != 0)
    {
        void* value5 = this->m80->m68;
        Object6* cur2 = (Object6*)value5;
        void* value8;
        do
        {
            value8 = cur2->m68;
            hkbInternal_hks_MemoryManager_release(this->m0->m10, cur2, 0x21 + 0x57, 0x21);
            cur2 = (Object6*)value8;
        } while (cur2 != 0);
    }
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor

// @f4 0x141a4aaa0
namespace ns_hkbInternal_LuaPlus_KeyValue_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void hkbInternal_LuaPlus_LuaObject_dtor(void*);

void hkbInternal_LuaPlus_KeyValue_dtor(Object* apArg1)
{
    hkbInternal_LuaPlus_LuaObject_dtor(&apArg1->m28);
    hkbInternal_LuaPlus_LuaObject_dtor(apArg1);
}
}   // namespace ns_hkbInternal_LuaPlus_KeyValue_dtor

// @f4 0x141a4ab20
namespace ns_hkbInternal_LuaPlus_LuaTableIterator_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    uint8_t pad29[0x27];
    unsigned char m50; // +0x50
};

void hkbInternal_LuaPlus_LuaObject_dtor(void*);

void hkbInternal_LuaPlus_LuaTableIterator_dtor(Object* apArg1)
{
    hkbInternal_LuaPlus_LuaObject_dtor(&apArg1->m50);
    hkbInternal_LuaPlus_LuaObject_dtor(&apArg1->m28);
    hkbInternal_LuaPlus_LuaObject_dtor(apArg1);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaTableIterator_dtor

// @f4 0x141a4aba0
namespace ns_hkbInternal_hks_StringPinner_dtor {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct GenericChunkHeader {
  unsigned long long m_flags;
};
struct ChunkHeader : GenericChunkHeader {
  ChunkHeader *m_next;
};
struct InternString : GenericChunkHeader {
  static const unsigned long long STATIC_BIT_MASK = 1ULL << 63;
  static const unsigned long long COMPILER_BIT_MASK = 1ULL << 62;
  unsigned long long m_lengthbits;
  unsigned m_hash;
  char m_data[30];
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
class StringPinner {
  struct Node {
    InternString *m_strings[32];
    Node *m_prev;
  };
  lua_State *m_state;
  StringPinner *m_prev;
  InternString **m_nextStringsPlace;
  Node m_firstNode;
  Node *m_currentNode;

  void unpin(InternString *const &slot) {
    slot->m_lengthbits &= ~InternString::COMPILER_BIT_MASK;
    InternString *string = slot;
    if (m_state->m_global->m_collector.isSweeping() &&
        !(string->m_lengthbits & InternString::STATIC_BIT_MASK))
      string->m_flags |= 1;
  }
  Node *releaseNode(Node *node) {
    Node *previous = node->m_prev;
    if (previous)
      m_state->m_global->m_memory.release(node, sizeof(Node), StringPinnerNode);
    return previous;
  }

public:
  ~StringPinner();
};

// src: PC_PDB_2019 0x141a4aba0
StringPinner::~StringPinner() {
  // The empty range has a sentinel one slot before the first string.
  // Keep that sentinel as an address and form a pointer only for occupied
  // slots.
  const size_t slotSize = sizeof(InternString *);
  for (uintptr_t slot =
           reinterpret_cast<uintptr_t>(m_nextStringsPlace) - slotSize;
       slot >= reinterpret_cast<uintptr_t>(m_currentNode->m_strings);
       slot -= slotSize)
    unpin(*reinterpret_cast<InternString **>(slot));
  Node *node = releaseNode(m_currentNode);
  while (node) {
    for (InternString **slot = node->m_strings; slot < node->m_strings + 32;
         ++slot)
      unpin(*slot);
    node = releaseNode(node);
  }
}
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StringPinner_dtor

// @f4 0x141a4ad60
namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign {
struct View {
    uint64_t data;
    uint64_t unk08;
    uint64_t begin;
    uint64_t end;

    View& operator=(const View& other)
    {
        if (this != &other)
        {
            if (other.end >= other.begin)
                end = begin - other.begin + other.end;
            else
                end = begin - 1;
            data = other.data;
            unk08 = other.unk08;
        }
        return *this;
    }
};

struct CopyObject {
    uint32_t unk00;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
    View view;
    uint32_t unk60;
    uint32_t unk64;
    uint64_t unk68;
};

CopyObject* hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign(CopyObject* dest, const CopyObject* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;
    dest->unk20 = src->unk20;
    dest->unk28 = src->unk28;
    dest->unk30 = src->unk30;
    dest->unk38 = src->unk38;
    dest->unk3c = src->unk3c;
    dest->view = src->view;
    dest->unk60 = src->unk60;
    dest->unk68 = src->unk68;
    return dest;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_operator_assign

// @f4 0x141a4ae00
namespace ns_hkbInternal_hks_CompilerToken_operator_eq {
// Compare the token's leading integer identifier to the supplied value.
bool hkbInternal_hks_CompilerToken_operator_eq(const int* token, int other)
{
    return *token == other;
}
}   // namespace ns_hkbInternal_hks_CompilerToken_operator_eq

// @f4 0x141a4ae10
namespace ns_hkbInternal_LuaPlus_LuaObject_operator_eq {
struct Object;

struct Object
{
    void* m0; // +0x0
};

int hkbInternal_LuaPlus_LuaState_Equal(void*, void*, void*);

bool hkbInternal_LuaPlus_LuaObject_operator_eq(Object* apArg1, void* apArg2)
{
    return ((hkbInternal_LuaPlus_LuaState_Equal(apArg1->m0, apArg1, apArg2)) != 0);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_operator_eq

// @f4 0x141a4ae90
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal {
// src: PC_PDB_2019 0x141a4ae90
namespace hkbInternal {
namespace hks {
struct Action { char pad[0x30]; };
struct Node { char buf[0x600]; Action* data; Node* next; };
struct Vec {
  void* m_state;
  char pad[0x618];
  Node* m_firstNode;
  Node* m_currentNode;
  char pad3[0x10];
  unsigned int m_size;
};
Action& hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal(const Vec* self, unsigned int index)
{
  unsigned int blk = index >> 5;
  unsigned int idx = index & 0x1f;
  if ((self->m_size >> 5) == blk)
    return self->m_currentNode->data[idx];
  Node* n = self->m_firstNode;
  if (blk) {
    unsigned long long i = blk;
    do { n = n->next; } while (--i);
  }
  return n->data[idx];
}
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal

// @f4 0x141a4aef0
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_2 {
namespace hkbInternal {
struct HksObject { uint64_t m_type; void* m_value; };
namespace hks {
template <class T, unsigned N, unsigned M>
class HksDynamicVector {
public:
    struct Page {
        T m_storage[N];   // 000
        T* m_data;        // 200
        Page* m_next;     // 208
    };
    T& operator[](unsigned index) const;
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
    Page* m_firstPage;   // 220
    Page* m_lastPage;    // 228
    uint64_t unk230;
    uint64_t unk238;
    unsigned m_size;     // 240
};
}}

using namespace hkbInternal;
using namespace hkbInternal::hks;

// src: PC_PDB_2019 0x141a4aef0
template <>
HksObject& HksDynamicVector<HksObject, 32, 2>::operator[](unsigned index) const {
    unsigned pageIndex = index / 32;
    unsigned offset = index % 32;
    if (m_size / 32 == pageIndex)
        return m_lastPage->m_data[offset];
    Page* page = m_firstPage;
    for (unsigned i = 0; i < pageIndex; ++i)
        page = page->m_next;
    return page->m_data[offset];
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_2

// @f4 0x141a4af50
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_3 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks {

namespace Method {
struct LocalInfo
{
    uint8_t unknown000[0x10];
};
}

struct DynamicVectorBlock
{
    uint8_t unknown000[0x100];
    Method::LocalInfo* data;
    DynamicVectorBlock* next;
};

class HksDynamicVector
{
public:
    Method::LocalInfo& hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_2(uint32_t index) const;

    uint8_t unknown000[0x120];
    DynamicVectorBlock* largeBlock;
    DynamicVectorBlock* smallBlock;
    uint8_t unknown130[0x10];
    uint32_t capacity;
};

Method::LocalInfo& HksDynamicVector::hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_2(uint32_t index) const
{
    uint32_t blockIndex = index >> 4;
    uint32_t smallIndex = index & 0xf;
    if ((capacity >> 4) == blockIndex)
    {
        return smallBlock->data[smallIndex];
    }
    DynamicVectorBlock* block = largeBlock;
    if (blockIndex != 0)
    {
        uint64_t steps = blockIndex;
        do
        {
            block = block->next;
        } while (--steps != 0);
    }
    return block->data[smallIndex];
}

} }
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_3

// @f4 0x141a4afb0
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_4 {
// src: PC_PDB_2019 0x141a4afb0
namespace hkbInternal {
namespace hks {
struct Statement { char pad[0x658]; };
struct Node { char buf[0x1960]; Statement* data; Node* next; };
struct Vec {
  void* m_state;
  char pad[0x1978];
  Node* m_firstNode;
  Node* m_currentNode;
  char pad3[0x10];
  unsigned int m_size;
};
Statement& hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_3(const Vec* self, unsigned int index)
{
  unsigned int blk = index >> 2;
  unsigned int idx = index & 3;
  if ((self->m_size >> 2) == blk)
    return self->m_currentNode->data[idx];
  Node* n = self->m_firstNode;
  if (blk) {
    unsigned long long i = blk;
    do { n = n->next; } while (--i);
  }
  return n->data[idx];
}
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_4

// @f4 0x141a4b010
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_5 {
// src: PC_PDB_2019 0x141a4b010
namespace hkbInternal {
struct hksInstruction { unsigned int code; };
namespace hks {
struct Node { hksInstruction buf[256]; hksInstruction* data; Node* next; };
struct Vec {
  void* m_state;
  char pad[0x418];
  Node* m_firstNode;
  Node* m_currentNode;
  char pad3[0x10];
  unsigned int m_size;
};
hksInstruction& hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_4(const Vec* self, unsigned int index)
{
  unsigned int blk = index >> 8;
  unsigned int idx = index & 0xff;
  if ((self->m_size >> 8) == blk)
    return self->m_currentNode->data[idx];
  Node* n = self->m_firstNode;
  if (blk) {
    unsigned long long i = blk;
    do { n = n->next; } while (--i);
  }
  return n->data[idx];
}
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_5

// @f4 0x141a4b070
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_6 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class FunctionGenerationState
{
public:
    uint8_t unknown000[0x1e10];
};

struct DynamicVector
{
    uint8_t unknown000[0x7840];
    FunctionGenerationState* data;
    DynamicVector* next;
    uint8_t unknown850[0x10];
    DynamicVector* firstPage;
    DynamicVector* inlinePage;
    uint8_t unknown870[0x10];
    uint32_t count;
};

FunctionGenerationState& hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_5(const DynamicVector* object, uint32_t index)
{
    uint32_t pageIndex = index >> 2;
    uint32_t elementIndex = index & 3;
    if ((object->count >> 2) == pageIndex)
    {
        DynamicVector* page = object->inlinePage;
        return page->data[elementIndex];
    }
    DynamicVector* page = object->firstPage;
    if (pageIndex != 0)
    {
        uint64_t remaining = pageIndex;
        do
        {
            page = page->next;
        } while (--remaining != 0);
    }
    return page->data[elementIndex];
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_6

// @f4 0x141a4b0d0
namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_7 {
// src: PC_PDB_2019 0x141a4b0d0
// Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp: element access of the chunked vector. Elements live in
// nodes of NodeSize items; the current (last) node is reached directly, others by walking from the first node.

namespace hkbInternal
{
    struct lua_State;
    enum HksObjectType { };

namespace hks
{
    struct StructProto;

    template <typename T, unsigned int NodeSize, unsigned int Growth>
    class HksDynamicVector
    {
    public:
        struct Node
        {
            T m_storage[NodeSize];      // 0x000
            T* m_data;                  // 0x180
            Node* m_next;               // 0x188
            Node* m_prev;               // 0x190
        };

        T& operator[](unsigned int index) const;

        lua_State* m_state;             // 0x000
        Node m_stackNode;               // 0x008
        Node* m_firstNode;              // 0x1a0
        Node* m_currentNode;            // 0x1a8
        T* m_bufferCurrentPlace;        // 0x1b0
        T* m_bufferNextPlace;           // 0x1b8
        unsigned int m_size;            // 0x1c0
        unsigned int m_storageSize;     // 0x1c4
    };

    template <typename T, unsigned int NodeSize, unsigned int Growth>
    T& HksDynamicVector<T, NodeSize, Growth>::operator[](unsigned int index) const
    {
        unsigned int nodeIndex = index / NodeSize;
        unsigned int offset = index % NodeSize;
        if (m_size / NodeSize == nodeIndex)
        {
            return m_currentNode->m_data[offset];
        }
        Node* node = m_firstNode;
        for (unsigned int i = 0; i < nodeIndex; ++i)
        {
            node = node->m_next;
        }
        return node->m_data[offset];
    }

    class CodeGenerator
    {
    public:
        class FunctionGenerationState
        {
        public:
            class TypeInfo
            {
            public:
                HksObjectType m_type;           // 0x00
                const StructProto* m_proto;     // 0x08
                int m_isStaticType;             // 0x10
            };
        };
    };

    template class HksDynamicVector<CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>;
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_operator_index_hkbScriptInternal_7

// @f4 0x141a4b130
namespace ns_hkbInternal_hks_HksStaticVector_operator_index {
int64_t hkbInternal_hks_HksStaticVector_operator_index(int64_t argument1,uint64_t argument2)
{
  return *(int64_t *)(argument1 + 0x168) + (argument2 & 0xffffffff) * 0x18;
}
}   // namespace ns_hkbInternal_hks_HksStaticVector_operator_index

// @f4 0x141a4b150
namespace ns_hkbInternal_LuaPlus_LuaTableIterator_operator_cast_bool {
struct Obj
{
    char pad[120];
    unsigned char f;
    unsigned char hkbInternal_LuaPlus_LuaTableIterator_operator_cast_bool();
};

unsigned char Obj::hkbInternal_LuaPlus_LuaTableIterator_operator_cast_bool()
{
    return f;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaTableIterator_operator_cast_bool

// @f4 0x141a4b160
namespace ns_hkbInternal_hks_SafePattern_operator_enum_hkbInternal_hks_state_type {
// src: PC_PDB_2019 0x141a4b160
// hkbInternal::hks::`anonymous namespace'::SafePattern::operator enum hkbInternal::hks::state_type
// The pattern keeps a pointer to its runtime state record; the record's first byte is the state.

namespace hkbInternal {
namespace hks {
namespace {

enum state_type : unsigned char {
    STATE_INVALID = 0,
    STATE_ACTIVE,
    STATE_INACTIVE,
};

struct PatternState {
    state_type state;   // +0x00
};

class SafePattern {
public:
    PatternState* m_pState;   // +0x00

    operator state_type();
};

SafePattern::operator state_type()
{
    return m_pState->state;
}

} // namespace
} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_SafePattern_operator_enum_hkbInternal_hks_state_type

// @f4 0x141a4b170
namespace ns_hkbInternal_hks_SafePattern_operator_mul {
struct Cursor {
    uint8_t* begin;
    uint8_t* limit;
};

uint8_t hkbInternal_hks_SafePattern_operator_mul(Cursor* cursor)
{
    uint8_t result = 0;
    uint8_t* p = cursor->begin;
    if (p <= cursor->limit)
        result = *p;
    return result;
}
}   // namespace ns_hkbInternal_hks_SafePattern_operator_mul

// @f4 0x141a4b180
namespace ns_hkbInternal_LuaPlus_LuaTableIterator_operator_inc {
void hkbInternal_LuaPlus_LuaTableIterator_Next(void*);

void* hkbInternal_LuaPlus_LuaTableIterator_operator_inc(void* apArg1)
{
    hkbInternal_LuaPlus_LuaTableIterator_Next(apArg1);
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaTableIterator_operator_inc

// @f4 0x141a4b1b0
namespace ns_hkbInternal_LuaPlus_KeyValue_operator_lt {
// src: PC_PDB_2019 0x141a4b1b0

namespace hkbInternal { namespace LuaPlus {

class LuaObject;
class LuaState { public: int LessThan(const LuaObject&, const LuaObject&); };
class LuaObject {
public:
    LuaState* state;
    unsigned int tag;
    unsigned char storage[28];

    unsigned int RawType() const { return tag & 15; }
    unsigned int Type() const {
        const unsigned int type = RawType();
        if (type == 9 || type == 10) return 6;
        return type;
    }
    bool IsNumber() const { return Type() == 3; }
    bool IsString() const { return Type() == 4; }
    bool IsWString() const { return Type() == 9; }
    bool operator<(const LuaObject& other) const {
        return state->LessThan(*this, other) != 0;
    }
};
struct KeyValue { LuaObject key, value; bool operator<(const KeyValue&) const; };

bool KeyValue::operator<(const KeyValue& right) const
{
    if (key.Type() == right.key.Type())
        return key < right.key;
    if (key.IsNumber())
        return true;
    if (key.IsString())
    {
        if (right.key.IsWString() || right.key.IsNumber())
            return false;
        return true;
    }
    return false;
}
} }
}   // namespace ns_hkbInternal_LuaPlus_KeyValue_operator_lt

// @f4 0x141a4b230
namespace ns_hkbInternal_LuaPlus_LuaObject_operator_lt {
struct Object;

struct Object
{
    void* m0; // +0x0
};

int hkbInternal_LuaPlus_LuaState_LessThan(void*, void*, void*);

bool hkbInternal_LuaPlus_LuaObject_operator_lt(Object* apArg1, void* apArg2)
{
    return ((hkbInternal_LuaPlus_LuaState_LessThan(apArg1->m0, apArg1, apArg2)) != 0);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_operator_lt

// @f4 0x141a4b250
namespace ns_hkbInternal_LuaPlus_SimpleList_CNode_scalar_deleting_dtor {
namespace hkbInternal {
namespace LuaPlus {

struct LuaObject
{
    char pad[0x28];
    ~LuaObject();
};

}
}

void FreeDefaultAlignedAllocation(void* ptr);

struct Target
{
    char pad0[0x10];
    hkbInternal::LuaPlus::LuaObject m10;
    hkbInternal::LuaPlus::LuaObject m38;
};

void* hkbInternal_LuaPlus_SimpleList_CNode_scalar_deleting_dtor(Target* aObject, int aFlag)
{
    hkbInternal::LuaPlus::LuaObject* object38 = &aObject->m38;
    hkbInternal::LuaPlus::LuaObject* object10 = &aObject->m10;
    object38->~LuaObject();
    object10->~LuaObject();
    if (aFlag & 1)
        FreeDefaultAlignedAllocation(aObject);
    return aObject;
}
}   // namespace ns_hkbInternal_LuaPlus_SimpleList_CNode_scalar_deleting_dtor

// @f4 0x141a4b2a0
namespace ns_hkbInternal_hks_ChunkVisitor_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_Visitor_vftable[];
void operator_delete_void(void*);
void hkbInternal_hks_Visitor_reset(Object*, int);

void* hkbInternal_hks_ChunkVisitor_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkbInternal_hks_Visitor_vftable;
    hkbInternal_hks_Visitor_reset(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_ChunkVisitor_scalar_deleting_dtor

// @f4 0x141a4b2e0
namespace ns_hkbInternal_hks_CodeGenerator_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_hks_CodeGenerator_dtor(void*, int);

void* hkbInternal_hks_CodeGenerator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_CodeGenerator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_scalar_deleting_dtor

// @f4 0x141a4b310
namespace ns_hkbInternal_hks_CompilerFuncObject_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
    uint8_t pad38[0x20];
    unsigned char m58; // +0x58
    uint8_t pad59[0x8f];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x931f];
    unsigned char m9408; // +0x9408
};

extern unsigned char hkbInternal_hks_CompilerStateInterface_vftable[];
void operator_delete_void(void*);
void hkbInternal_hks_HksCharacterBuffer_dtor(void*);
void hkbInternal_hks_CodeGenerator_dtor(void*);
void hkbInternal_hks_Preprocessor_dtor(void*, int);

void* hkbInternal_hks_CompilerFuncObject_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    hkbInternal_hks_Preprocessor_dtor(&apArg1->m9408, apArg2);
    hkbInternal_hks_CodeGenerator_dtor(&apArg1->me8);
    hkbInternal_hks_HksCharacterBuffer_dtor(&apArg1->m58);
    apArg1->m30 = hkbInternal_hks_CompilerStateInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CompilerFuncObject_scalar_deleting_dtor

// @f4 0x141a4b370
namespace ns_hkbInternal_hks_CompilerParseAcceptor_scalar_deleting_dtor {
void operator_delete_void(void *object);

extern void *hkbInternal_hks_CompilerParseAcceptor_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkbInternal_hks_CompilerParseAcceptor_scalar_deleting_dtor(UnkObject *object, unsigned char flags)
{
    object->vftable = &hkbInternal_hks_CompilerParseAcceptor_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_hkbInternal_hks_CompilerParseAcceptor_scalar_deleting_dtor

// @f4 0x141a4b3a0
namespace ns_hkbInternal_hks_CompilerStateInterface_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_CompilerStateInterface_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkbInternal_hks_CompilerStateInterface_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_CompilerStateInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CompilerStateInterface_scalar_deleting_dtor

// @f4 0x141a4b3d0
namespace ns_hkbInternal_hks_DebugInstance_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_hks_DebugInstance_dtor(void*, int);

void* hkbInternal_hks_DebugInstance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_DebugInstance_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_DebugInstance_scalar_deleting_dtor

// @f4 0x141a4b400
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(void*, int);

void* hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_ExpListEntry_scalar_deleting_dtor

// @f4 0x141a4b430
namespace ns_hkbInternal_hks_FrequencyProfiler_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_IProfiler_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkbInternal_hks_FrequencyProfiler_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_IProfiler_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_scalar_deleting_dtor

// @f4 0x141a4b460
namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_dtor(void*, int);

void* hkbInternal_hks_CodeGenerator_FunctionGenerationState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_CodeGenerator_FunctionGenerationState_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_FunctionGenerationState_scalar_deleting_dtor

// @f4 0x141a4b490
namespace ns_hkbInternal_hks_GettableProfiler_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_IProfiler_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkbInternal_hks_GettableProfiler_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_IProfiler_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_scalar_deleting_dtor

// @f4 0x141a4b4c0
namespace ns_hkbInternal_hks_HeapVisualizer_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_hks_HeapVisualizer_dtor(void*, int);

void* hkbInternal_hks_HeapVisualizer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_HeapVisualizer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_HeapVisualizer_scalar_deleting_dtor

// @f4 0x141a4b4f0
namespace ns_hkbInternal_hks_IProfiler_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_IProfiler_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkbInternal_hks_IProfiler_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_IProfiler_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_IProfiler_scalar_deleting_dtor

// @f4 0x141a4b520
namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_LuaPlus_LuaStateOutFile_dtor(void*, int);

void* hkbInternal_LuaPlus_LuaStateOutFile_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_LuaPlus_LuaStateOutFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaStateOutFile_scalar_deleting_dtor

// @f4 0x141a4b550
namespace ns_hkbInternal_hks_MemoryAllocationsByType_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_Visitor_vftable[];
void operator_delete_void(void*);
void hkbInternal_hks_Visitor_reset(Object*, int);

void* hkbInternal_hks_MemoryAllocationsByType_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkbInternal_hks_Visitor_vftable;
    hkbInternal_hks_Visitor_reset(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_MemoryAllocationsByType_scalar_deleting_dtor

// @f4 0x141a4b590
namespace ns_hkbInternal_hks_Preprocessor_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_hks_Preprocessor_dtor(void*, int);

void* hkbInternal_hks_Preprocessor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_Preprocessor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_scalar_deleting_dtor

// @f4 0x141a4b5c0
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_CompilerStateInterface_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkbInternal_hks_Preprocessor_PreprocessorStateProxy_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_CompilerStateInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_scalar_deleting_dtor

// @f4 0x141a4b5f0
namespace ns_hkbInternal_hks_ReachableChunksAreValid_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_Visitor_vftable[];
void operator_delete_void(void*);
void hkbInternal_hks_Visitor_reset(Object*, int);

void* hkbInternal_hks_ReachableChunksAreValid_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkbInternal_hks_Visitor_vftable;
    hkbInternal_hks_Visitor_reset(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_ReachableChunksAreValid_scalar_deleting_dtor

// @f4 0x141a4b630
namespace ns_hkbInternal_hks_SimpleCompilerState_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_CompilerStateInterface_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkbInternal_hks_SimpleCompilerState_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkbInternal_hks_CompilerStateInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_scalar_deleting_dtor

// @f4 0x141a4b660
namespace ns_hkbInternal_hks_Preprocessor_Statement_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal(void*, int);

void* hkbInternal_hks_Preprocessor_Statement_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_Statement_scalar_deleting_dtor

// @f4 0x141a4b690
namespace ns_hkbInternal_hks_StringPinner_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_hks_StringPinner_dtor(void*, int);

void* hkbInternal_hks_StringPinner_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_StringPinner_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_StringPinner_scalar_deleting_dtor

// @f4 0x141a4b6c0
namespace ns_hkbInternal_hks_Visitor_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbInternal_hks_Visitor_vftable[];
void operator_delete_void(void*);
void hkbInternal_hks_Visitor_reset(Object*, int);

void* hkbInternal_hks_Visitor_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkbInternal_hks_Visitor_vftable;
    hkbInternal_hks_Visitor_reset(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_Visitor_scalar_deleting_dtor

// @f4 0x141a4b700
namespace ns_hkbInternal_hks_netTransport_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_hks_netTransport_dtor(void*, int);

void* hkbInternal_hks_netTransport_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_netTransport_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_netTransport_scalar_deleting_dtor

// @f4 0x141a4b730
namespace ns_hkbInternal_hks_netTransportTCPIP_scalar_deleting_dtor {
void operator_delete_void(void*);
void hkbInternal_hks_netTransport_dtor(void*, int);

void* hkbInternal_hks_netTransportTCPIP_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    hkbInternal_hks_netTransport_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1);
    }
    return apArg1;
}
}   // namespace ns_hkbInternal_hks_netTransportTCPIP_scalar_deleting_dtor

// @f4 0x141a4b8b0
namespace ns_hkbInternal_LuaPlus_LuaState_CreateTable {
extern void hkbInternal_lua_createtable(uint64_t, uint64_t, uint64_t);

int64_t * hkbInternal_LuaPlus_LuaState_CreateTable(int64_t argument1,int64_t *argument2,uint32_t argument3,uint32_t argument4)
{
  int64_t value1;

  hkbInternal_lua_createtable((uint64_t)(argument1), (uint64_t)(argument3), (uint64_t)(argument4));
  value1 = *(int64_t *)(argument1 + 0x48);
  *argument2 = argument1;
  *(int *)(argument2 + 1) = (int)((value1 - *(int64_t *)(argument1 + 0x50)) >> 4);
  return argument2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_CreateTable

// @f4 0x141a4b9d0
namespace ns_hkbInternal_LuaPlus_LuaObject_GetBoolean {
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t m_Type;
        uint32_t m_Pad;
        uint32_t m_Value;
        uint32_t m_Pad2;
    };
    struct LuaState;
    namespace LuaPlus
    {
        class LuaObject
        {
        public:
            LuaState* m_state;
            HksObject m_object;
            LuaObject* m_next;
            LuaObject* m_prev;
            bool GetBoolean() const;
        };
    }
}

// src: PC_PDB_2019 0x141a4b9d0
bool hkbInternal::LuaPlus::LuaObject::GetBoolean() const
{
    unsigned int t = m_object.m_Type & 0xFu;
    return !!(t ? (t != 1 || m_object.m_Value != 0) : 0);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetBoolean

// @f4 0x141a4ba00
namespace ns_hkbInternal_LuaPlus_LuaObject_GetCState {
// src: PC_PDB_2019 0x141a4ba00
struct hkbInternal_LuaPlus_LuaObject_GetCState
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkbInternal_LuaPlus_LuaObject_GetCState::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaObject_GetCState

// @f4 0x141a4ba10
namespace ns_hkbInternal_LuaPlus_LuaState_GetCState {
// src: PC_PDB_2019 0x141a4ba10  hkbInternal::lua_State* hkbInternal::LuaPlus::LuaState::GetCState() const
struct hkbInternal_LuaPlus_LuaState_GetCState
{
    hkbInternal_LuaPlus_LuaState_GetCState();
};

hkbInternal_LuaPlus_LuaState_GetCState::hkbInternal_LuaPlus_LuaState_GetCState()
{
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_GetCState

// @f4 0x141a4ba20
namespace ns_hkbInternal_LuaPlus_LuaState_GetGlobal {
struct ErrorContext
{
    void* unk00;
    int32_t code;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ErrorSource
{
    void* unk00;
    int32_t code;
};

void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject(ErrorContext* context, ErrorSource* source);
void hkbInternal_LuaPlus_LuaObject_operator_index_char(ErrorContext* context, void* target, void* arg);
void hkbInternal_LuaPlus_LuaObject_dtor(ErrorContext* context);

void* hkbInternal_LuaPlus_LuaState_GetGlobal(void* target, void* arg, void* extra)
{
    ErrorSource source;
    source.unk00 = target;
    source.code = -10002;

    ErrorContext context;
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject(&context, &source);
    hkbInternal_LuaPlus_LuaObject_operator_index_char(&context, arg, extra);
    hkbInternal_LuaPlus_LuaObject_dtor(&context);

    return arg;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_GetGlobal

// @f4 0x141a4ba80
namespace ns_hkbInternal_LuaPlus_LuaState_GetGlobals {
struct StackObj20
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

void hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject(void*, void*);

void* hkbInternal_LuaPlus_LuaState_GetGlobals(void* apArg1, void* apArg2)
{
    StackObj20 tmp;
    tmp.m0 = apArg1;
    tmp.m8 = 0xffffd8ee;
    hkbInternal_LuaPlus_LuaObject_ctor_hkbInternal_LuaPlus_LuaStackObject(apArg2, &tmp);
    return apArg2;
}
}   // namespace ns_hkbInternal_LuaPlus_LuaState_GetGlobals

// @f4 0x141a4bba0
namespace ns_hkbInternal_hks_Breakpoint_Init {
extern void hkbInternal_hkss_stringCopy(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_Breakpoint_Init(int64_t argument1,uint64_t argument2,uint32_t argument3)
{
  hkbInternal_hkss_stringCopy((uint64_t)(argument1), (uint64_t)(0x200), (uint64_t)(argument2));
  *(uint32_t *)(argument1 + 0x420) = argument3;
  *(uint8_t *)(argument1 + 0x200) = 0;
  *(uint64_t *)(argument1 + 0x400) = 0;
  *(uint64_t *)(argument1 + 0x408) = 0;
  *(uint64_t *)(argument1 + 0x410) = 0;
  *(uint64_t *)(argument1 + 0x418) = 0;
  *(uint64_t *)(argument1 + 0x424) = 0;
  *(uint32_t *)(argument1 + 0x42c) = 2;
  return;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_Init

// @f4 0x141a4bdd0
namespace ns_hkbInternal_MakeString {
// src: PC_PDB_2019 0x141a4bdd0
//
// hkbInternal::MakeString: wrap an interned script string in the tagged value the
// script VM passes around, and hand that value back.

namespace hkbInternal
{
	namespace hks
	{
		// Header every chunk of the script heap starts with.
		class GenericChunkHeader
		{
		public:
			void* m_pChunk;      // +0x00
		};

		// An interned string: its length bits, a hash and the characters.
		class InternString : public GenericChunkHeader
		{
		public:
			unsigned long long m_lengthbits;   // +0x08
			unsigned int       m_hash;         // +0x10
			char               m_data[30];     // +0x14
		};
	}

	// The value part of a script object: whichever of these the tag selects.
	union HksValue
	{
		void*              m_pObject;
		hks::InternString* m_pString;
		int                m_int;
		double             m_real;
	};

	// A tagged script value.
	struct HksObject
	{
		unsigned int t;   // +0x00
		HksValue     v;   // +0x08
	};

	HksObject MakeString(hks::InternString* str);
}

hkbInternal::HksObject hkbInternal::MakeString(hks::InternString* str)
{
	// The tag the VM uses for a string value.
	enum { HKS_TYPE_STRING = 4 };

	HksObject obj;
	obj.t = HKS_TYPE_STRING;
	obj.v.m_pString = str;
	HksObject copy = obj;
	return copy;
}
}   // namespace ns_hkbInternal_MakeString

// @f4 0x141a4bdf0
namespace ns_hkbInternal_hks_Breakpoint_Matches {
struct Object;

struct Object
{
    uint8_t pad0[0x420];
    int m420; // +0x420
};

unsigned char hkbInternal_hks_Breakpoint_SameFileAs(Object*, void*, int);

bool hkbInternal_hks_Breakpoint_Matches(Object* apArg1, void* apArg2, int apArg3)
{
    if (apArg3 != apArg1->m420)
    {
        return 0;
    }
    return ((hkbInternal_hks_Breakpoint_SameFileAs(apArg1, apArg2, apArg3)) != 0);
}
}   // namespace ns_hkbInternal_hks_Breakpoint_Matches

// @f4 0x141a4c220
namespace ns_hkbInternal_hks_StringReader_Read {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
};


void* hkbInternal_hks_StringReader_Read(void* apArg1, Object* apArg2, Object2* apArg3)
{
    if (apArg2->m10 == 0)
    {
        return 0;
    }
    apArg3->m0 = apArg2->m10;
    void* value = apArg2->m0;
    apArg2->m10 = 0;
    return value;
}
}   // namespace ns_hkbInternal_hks_StringReader_Read

// @f4 0x141a4c2f0
namespace ns_hkbInternal_LuaPlus_LuaTableIterator_Reset {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
};

void hkbInternal_LuaPlus_LuaObject_AssignNil(void*, void*);
void hkbInternal_LuaPlus_LuaTableIterator_Next(void*);

void hkbInternal_LuaPlus_LuaTableIterator_Reset(Object* apArg1)
{
    hkbInternal_LuaPlus_LuaObject_AssignNil(&apArg1->m28, apArg1->m0);
    hkbInternal_LuaPlus_LuaTableIterator_Next(apArg1);
}
}   // namespace ns_hkbInternal_LuaPlus_LuaTableIterator_Reset

// @f4 0x141a4c350
namespace ns_hkbInternal_hks_SET_INSN_ARGB {
struct HksInsnDesc
{
    unsigned long long q0;
    unsigned int d8;
    unsigned int mode;
    unsigned long long q10;
    unsigned long long q18;
    unsigned long long q20;
    unsigned long long q28;
};

extern const HksInsnDesc hkbInternal_hks_s_opcodeDesc[];

namespace hkbInternal
{
namespace hks
{
// src: PC_PDB_2019 0x141a4c350
unsigned int SET_INSN_ARGB(unsigned int op, unsigned int newB)
{
    const HksInsnDesc desc = hkbInternal_hks_s_opcodeDesc[static_cast<unsigned char>(op >> 25) & 0x7f];
    if (desc.mode == 2 || desc.mode == 4)
        return static_cast<unsigned int>((static_cast<unsigned long long>(op) & 0xfc01ffffULL) | (static_cast<unsigned long long>(newB & 0x1ffu) << 17));
    return static_cast<unsigned int>((static_cast<unsigned long long>(op) & 0xfe01ffffULL) | (static_cast<unsigned long long>(newB & 0xffu) << 17));
}
}
}
}   // namespace ns_hkbInternal_hks_SET_INSN_ARGB

// @f4 0x141a4c450
namespace ns_hkbInternal_hks_SET_INSN_OPCODE {
namespace hkbInternal {
namespace hks {

// One row of the opcode description table (48 bytes); only the argument modes at +4 and +0xc are read here.
struct OpcodeInfo {
    int m_opcode;
    int m_argModeA;
    int m_reserved08;
    int m_argModeB;
    const char* m_name;     // 0x10 (assumed)
    void* m_reserved18[3];
};

unsigned int SET_INSN_OPCODE(unsigned int op, unsigned int newOpcode);

}
}

extern const hkbInternal::hks::OpcodeInfo hkbInternal_hks_s_opcodeDesc[];   // the opcode description table

// src: PC_PDB_2019 0x141a4c450
unsigned int hkbInternal::hks::SET_INSN_OPCODE(unsigned int op, unsigned int newOpcode)
{
    const OpcodeInfo info = hkbInternal_hks_s_opcodeDesc[static_cast<unsigned char>(op >> 25) & 0x7f];
    if (info.m_argModeA == 0 && (info.m_argModeB == 2 || info.m_argModeB == 4))
        return static_cast<unsigned int>((static_cast<size_t>(newOpcode & 0x7e) << 25) | (op & 0x3ffffff));
    return static_cast<unsigned int>((static_cast<size_t>(newOpcode & 0x7f) << 25) | (op & 0x1ffffff));
}
}   // namespace ns_hkbInternal_hks_SET_INSN_OPCODE

// @f4 0x141a4c540
namespace ns_hkbInternal_hks_S_API_STACK_PUSH3 {
struct Vec2 {
    uint64_t x;
    uint64_t y;
};

struct Builder {
    uint8_t unk00[0x48];
    Vec2* cursor;
};

Vec2* hkbInternal_hks_S_API_STACK_PUSH3(Builder* builder, Vec2* a, Vec2* b, Vec2* c)
{
    Vec2* out = builder->cursor;

    Vec2 va = *a;
    Vec2 vb = *b;
    Vec2 vc = *c;

    out[0] = va;
    out[1] = vb;
    out[2] = vc;

    builder->cursor = out + 3;
    return out + 3;
}
}   // namespace ns_hkbInternal_hks_S_API_STACK_PUSH3

// @f4 0x141a4c5a0
namespace ns_hkbInternal_hks_S_API_STACK_PUSH {
struct Vec2 {
    uint64_t x;
    uint64_t y;
};

struct Builder {
    uint8_t unk00[0x48];
    Vec2* cursor;
};

Vec2* hkbInternal_hks_S_API_STACK_PUSH(Builder* builder, Vec2* a, Vec2* b, Vec2* c)
{
    Vec2* out = builder->cursor;

    Vec2 va = *a;
    Vec2 vb = *b;
    Vec2 vc = *c;

    out[0] = va;
    out[1] = vb;
    out[2] = vc;

    builder->cursor = out + 3;
    return out + 3;
}
}   // namespace ns_hkbInternal_hks_S_API_STACK_PUSH

// @f4 0x141a4c710
namespace ns_hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_Sort {
namespace hkbInternal
{
    namespace LuaPlus
    {
        class LuaObject;

        class LuaState
        {
        public:
            int LessThan(const LuaObject& lhs, const LuaObject& rhs);
        };

        enum
        {
            LUA_TNUMBER = 3,
            LUA_TSTRING = 4,
            LUA_TFUNCTION = 6,
            LUA_TIFUNCTION = 9,
            LUA_TCFUNCTION = 10
        };

        class LuaObject
        {
        public:
            int Type() const
            {
                int type = m_type & 0xF;
                if (type == LUA_TIFUNCTION || type == LUA_TCFUNCTION)
                    return LUA_TFUNCTION;
                return type;
            }

            bool IsNumber() const
            {
                return Type() == LUA_TNUMBER;
            }

            bool IsString() const
            {
                return Type() == LUA_TSTRING;
            }

            bool operator<(const LuaObject& rhs) const
            {
                if (Type() == rhs.Type())
                    return m_state->LessThan(*this, rhs) != 0;
                if (IsNumber())
                    return true;
                if (IsString() && !rhs.IsNumber())
                    return true;
                return false;
            }

            LuaState* m_state;
            uint32_t m_type;
            uint32_t unk0C;
            uint64_t m_value;
        };

        struct KeyValue
        {
            bool operator<(const KeyValue& rhs) const
            {
                return key < rhs.key;
            }

            LuaObject key;
            LuaObject value;
        };

        template <class T>
        class SimpleList
        {
        public:
            struct CNode
            {
                CNode* next;
                CNode* prev;
                T data;
            };

            void Sort();

            CNode* head;
            CNode* tail;
        };

        // src: PC_PDB_2019 0x141a4c710
        template <class T>
        void SimpleList<T>::Sort()
        {
            if (!head)
                return;
            CNode* node = head->next;
            while (node)
            {
                CNode* insertBefore = node;
                while (insertBefore->prev && node->data < insertBefore->prev->data)
                    insertBefore = insertBefore->prev;

                CNode* next = node->next;
                if (node != insertBefore)
                {
                    if (node == tail)
                        tail = node->prev;
                    else
                        node->next->prev = node->prev;
                    node->prev->next = node->next;

                    if (insertBefore->prev)
                        insertBefore->prev->next = node;
                    else
                        head = node;
                    node->prev = insertBefore->prev;
                    node->next = insertBefore;
                    insertBefore->prev = node;
                }
                node = next;
            }
        }

        template void SimpleList<KeyValue>::Sort();
    }
}
}   // namespace ns_hkbInternal_LuaPlus_SimpleList_hkbInternal_LuaPlus_KeyValue_Sort

// @f4 0x141a4c920
namespace ns_hkbInternal_hks_MemoryBuffer_Write_hkbInternal_lua_State_void_u_int64_void {
extern void hkbInternal_hks_MemoryBuffer_grow(uint64_t);

uint64_t hkbInternal_hks_MemoryBuffer_Write(uint64_t argument1,uint8_t *argument2,int64_t argument3,int64_t *argument4)
{
  for (; argument3 != 0; argument3 = argument3 + -1) {
    if (argument4[2] == argument4[1]) {
      hkbInternal_hks_MemoryBuffer_grow((uint64_t)(argument4));
    }
    *(uint8_t *)(argument4[2] + *argument4) = *argument2;
    argument4[2] = argument4[2] + 1;
    argument2 = argument2 + 1;
  }
  return 0;
}
}   // namespace ns_hkbInternal_hks_MemoryBuffer_Write_hkbInternal_lua_State_void_u_int64_void

// @f4 0x141a4ca10
namespace ns_hkbInternal_hks_Visitor_addToVisitedList {
namespace hkbInternal {

struct lua_Alloc
{
    void* (*alloc)(void* ud, void* ptr, size_t osize, size_t nsize);
    void* ud;
};

struct lua_State
{
    char pad00[0x10];
    lua_Alloc* pAlloc;      // 0x10
};

namespace hks {

class Visitor
{
public:
    virtual void v0();

protected:
    class Node
    {
    public:
        Node(const void* o) throw() : obj(o), left(0), right(0) {}
        void insert(Node* node) throw();

        const void* obj;
        Node* left;
        Node* right;
    };

    void addToVisitedList(const void* obj);

    Node* visited;          // 0x08
    lua_State* m_state;     // 0x10
};

// src: PC_PDB_2019 0x141a4ca10
void Visitor::addToVisitedList(const void* obj)
{
    lua_Alloc* a = m_state->pAlloc;
    Node* node = new (a->alloc(a->ud, 0, 0, sizeof(Node))) Node(obj);
    Node* root = visited;
    if (root)
    {
        if (node->obj < root->obj)
        {
            if (root->left)
                root->left->insert(node);
            else
                root->left = node;
        }
        else if (node->obj > root->obj)
        {
            if (root->right)
                root->right->insert(node);
            else
                root->right = node;
        }
    }
    else
    {
        visited = node;
    }
}

}
}
}   // namespace ns_hkbInternal_hks_Visitor_addToVisitedList

// @f4 0x141a4cae0
namespace ns_hkbInternal_hks_CallStack_adjustLuaParams {
namespace hkbInternal
{
    struct lua_State;
    struct hksInstruction;

    // src: PC_PDB_2019 (HksObject, 16 bytes): a type tag and a value
    struct HksObject
    {
        unsigned int t;            // 0x00
        unsigned __int64 v;        // 0x08 HksValue
    };

    namespace hks
    {
        struct Method;
        struct HashTable;
        struct UpValue;
        struct HksGlobal;

        // src: PC_PDB_2019 (ChunkHeader); fields reasoned
        struct ChunkHeader
        {
            void* m_vtable;
            int m_refCount;
            unsigned int m_flags;
        };

        // src: PC_PDB_2019 (HksClosure, 0x40 bytes)
        struct HksClosure : public ChunkHeader
        {
            // A copy of the method's call facts.  src: PC_PDB_2019 (HksClosure::MethodCache at 0x21, packed); fields reasoned
#pragma pack(push, 1)
            struct MethodCache
            {
                const hksInstruction* m_code;     // 0x00
                HksObject* m_consts;              // 0x08
                unsigned short m_maxStackSize;    // 0x10
                unsigned char m_flags;            // 0x12 2: takes varargs, 4: wants the arg table
                unsigned char m_numParams;        // 0x13
                unsigned char m_pad14[3];
            };
#pragma pack(pop)

            Method* m_method;                   // 0x10
            HashTable* m_env;                   // 0x18
            unsigned char m_mayHaveUpvalues;    // 0x20
            MethodCache m_cache;                // 0x21
            UpValue* m_upvalues[1];             // 0x38
        };

        // src: PC_PDB_2019 (ApiStack); fields reasoned from the stack operations
        struct ApiStack
        {
            HksObject* top;      // 0x00
            HksObject* base;     // 0x08
            HksObject* limit;    // 0x10
            HksObject* bottom;   // 0x18
        };

        // src: PC_PDB_2019 (CallStack, 0x30 bytes)
        class CallStack
        {
        public:
            // src: PC_PDB_2019 (CallStack::ActivationRecord); fields before m_numVarArgs not modelled
            struct ActivationRecord
            {
                unsigned char m_unk00[0x12];
                unsigned short m_numVarArgs;   // 0x12
            };

            HksObject* adjustLuaParams(lua_State* s, HksClosure* closure, HksObject* function, HksObject* arg_end);
            void growApiStack(lua_State* s, int amount);   // src: PC_PDB_2019 0x141a076a0

        private:
            void createArgTable(lua_State* s, HksClosure* closure, HksObject* argTable, HksObject* function);   // src: PC_PDB_2019 0x141a07540

        public:
            ActivationRecord* m_records;                  // 0x00
            ActivationRecord* m_lastrecord;               // 0x08
            ActivationRecord* m_current;                  // 0x10
            const hksInstruction* m_current_lua_pc;       // 0x18
            const hksInstruction* m_hook_return_addr;     // 0x20
            int m_hook_level;                             // 0x28
        };
    }

    // src: PC_PDB_2019 (lua_State, 0xe8 bytes); only the fields up to the API stack
    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;        // 0x10
        hks::CallStack m_callStack;      // 0x18
        hks::ApiStack m_apistack;        // 0x48
    };

    namespace ktl
    {
        template <class T>
        void krotate(T* first, int num, int amount);   // src: PC_PDB_2019 0x141a45a60 (HksObject)
    }

    // src: PC_PDB_2019 0x141a4cae0
    // Moves the arguments of a call to a vararg function so that its fixed parameters follow the extra ones, and sets up
    // the new frame's base and top.
    HksObject* hks::CallStack::adjustLuaParams(lua_State* s, HksClosure* closure, HksObject* function, HksObject* arg_end)
    {
        // Q14: the argument count first, then the parameter count and the stack size (other orders change the register and
        // spill slot of the parameter count)
        const int numArgs = static_cast<int>(arg_end - function);
        const int numParams = closure->m_cache.m_numParams;
        const unsigned int maxStackSize = closure->m_cache.m_maxStackSize;
        HksObject* newTop = arg_end + 1 + maxStackSize;

        if (newTop > s->m_apistack.limit)
        {
            const __int64 functionIndex = function - s->m_apistack.bottom;
            const __int64 argEndIndex = arg_end - s->m_apistack.bottom;
            growApiStack(s, static_cast<int>(newTop - s->m_apistack.top));
            function = s->m_apistack.bottom + functionIndex;
            arg_end = s->m_apistack.bottom + argEndIndex;
        }

        HksObject* base = function + 1;
        if (closure->m_cache.m_flags & 2)
        {
            const int numExtra = static_cast<int>(arg_end - numParams - base);
            const int numVarArgs = numExtra > 0 ? numExtra : 0;
            if (numVarArgs)
            {
                m_current->m_numVarArgs = static_cast<unsigned short>(numVarArgs);
                ktl::krotate<HksObject>(function, numArgs, numVarArgs);
                base += numVarArgs;
            }
            if (closure->m_cache.m_flags & 4)
                createArgTable(s, closure, base + numParams, function);
            else
                base[numParams].t = 0;
        }

        s->m_apistack.base = base;
        while (arg_end < base + numParams)
        {
            arg_end->t = 0;
            ++arg_end;
        }
        s->m_apistack.top = base + maxStackSize;
        return base;
    }
}
}   // namespace ns_hkbInternal_hks_CallStack_adjustLuaParams

// @f4 0x141a4ccd0
namespace ns_hkbInternal_hks_StructInst_arrayInsert {
// src: PC_PDB_2019 0x141a4ccd0

namespace hkbInternal {

struct lua_State;
struct HksObject;

namespace hks {

struct HashTable {
    void insertInteger(lua_State* s, int k, const HksObject* value);
};

struct StructInst {
    HashTable* ensureBackTableForArrayInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, int k);
    void arrayInsert(lua_State* s, int k, const HksObject* value);
};

void StructInst::arrayInsert(lua_State* s, int k, const HksObject* value) {
    HashTable* backTable = ensureBackTableForArrayInsert(s, 0, 0, k);
    backTable->insertInteger(s, k, value);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StructInst_arrayInsert

// @f4 0x141a4cd70
namespace ns_hkbInternal_hks_callCFunction {
typedef void (*Callback1V)(uint64_t);
extern void hkbInternal_hksi_luaL_error(uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_callCFunction(int64_t argument1,int64_t argument2)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument2 + 0x10);
  *(int *)(argument1 + 0x98) = *(int *)(argument1 + 0x98) + 1;
  if (0x80 < *(int *)(argument1 + 0x98)) {
    hkbInternal_hksi_luaL_error((uint64_t)(argument1), (uint64_t)("C stack overflow: too many (%d) nested C function calls.\n"), (uint64_t)(0x80));
  }
  ((Callback1V)(value1))((uint64_t)(argument1));
  *(int *)(argument1 + 0x98) = *(int *)(argument1 + 0x98) + -1;
  return;
}
}   // namespace ns_hkbInternal_hks_callCFunction

// @f4 0x141a4cdc0
namespace ns_hkbInternal_hks_HksStaticVector_canPush {
uint64_t hkbInternal_hks_HksStaticVector_canPush(int64_t argument1)
{
  if ((*(uint64_t *)(argument1 + 0x170) < *(uint64_t *)(argument1 + 0x168)) ||
     ((uint32_t)((int64_t)(*(uint64_t *)(argument1 + 0x170) - *(uint64_t *)(argument1 + 0x168)) / 0x18) <
      0xe)) {
    return 1;
  }
  return 0;
}
}   // namespace ns_hkbInternal_hks_HksStaticVector_canPush

// @f4 0x141a4ce00
namespace ns_hkbInternal_hks_StructSlot_checkAssignmentType {
namespace hkbInternal
{
namespace hks
{

struct Metatable;
struct HashTable;

// Value payload of a script object; only the closure form is read here.
union HksValue  // src: PDB 1.10.155
{
    struct cclosure* cClosure;
    struct HashTable* table;
    void* ptr;
    float number;
    int boolean;
};

// Tagged script value; t carries the value type in its low four bits.
struct HksObject  // src: PDB 1.10.155
{
    unsigned int t;
    HksValue v;
};

// Common header of every script heap chunk.
struct ChunkHeader  // src: PDB 1.10.155
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct Metatable  // src: PDB 1.10.155
{
};

// Environment (hash) table owned by a closure; m_meta carries the prototype tag.
struct HashTable : ChunkHeader  // src: PDB 1.10.155
{
    Metatable* m_meta;
    unsigned int m_version;
    unsigned int m_mask;
};

// Script closure with a closure environment.
struct cclosure : ChunkHeader  // src: PDB 1.10.155
{
    int (*m_function)(void*);
    HashTable* m_env;
};

// One named slot of a struct prototype.
struct StructSlot  // src: PDB 1.10.155
{
    void* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;

    int checkAssignmentType(const HksObject* obj) const;  // src: PC_PDB_2019 0x141a4ce00
};

// A slot accepts an object when the object is empty, or when its type matches
// the slot type; closure-typed slots also require the same prototype index.
int StructSlot::checkAssignmentType(const HksObject* obj) const
{
    if ((obj->t & 0xF) != 0)
    {
        unsigned char slotType = m_type;
        if (slotType != 0)
        {
            if ((obj->t & 0xF) != slotType)
            {
                return false;
            }
            if (slotType == 12
                && *reinterpret_cast<const unsigned short*>(
                       reinterpret_cast<const char*>(&obj->v.cClosure->m_env->m_meta) + 4) != m_protoIndex)
            {
                return false;
            }
        }
    }
    return true;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StructSlot_checkAssignmentType

// @f4 0x141a4ce50
namespace ns_hkbInternal_hks_GarbageCollector_checkIncrement {
// src: PC_PDB_2019 0x141a4ce50

namespace hkbInternal
{
namespace hks
{

struct VisitData_Header
{
};

// The collector hands its remaining steps to the visitor; only what this check touches is
// declared here.
class GarbageCollector
{
private:
    void checkIncrement(VisitData_Header* data);

    __declspec(noreturn) void yield(VisitData_Header* data);

    int m_target;     // 0x00
    int m_stepsLeft;  // 0x04
    int m_stepLimit;  // 0x08
};

void GarbageCollector::checkIncrement(VisitData_Header* data)
{
    if (m_stepsLeft < m_target)
        yield(data);
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_checkIncrement

// @f4 0x141a4ce80
namespace ns_hkbInternal_hks_GarbageCollector_checkLocalIncrement {
// src: PC_PDB_2019 0x141a4ce80

namespace hkbInternal
{

struct VisitData_Header
{
};

namespace hks
{

// The collector reports to the state it runs for; only what this check touches is declared here.
class GarbageCollector
{
private:
    void checkLocalIncrement(int localStepsLeft);

    int m_target;     // 0x00
    int m_stepsLeft;  // 0x04
    int m_stepLimit;  // 0x08
};

// Hands the collector over to the visitor.
__declspec(noreturn) void hkbInternal_hks_GarbageCollector_yield(GarbageCollector* self, VisitData_Header* data);

void GarbageCollector::checkLocalIncrement(int localStepsLeft)
{
    if (localStepsLeft < m_target)
        hkbInternal_hks_GarbageCollector_yield(this, 0);
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_checkLocalIncrement

// @f4 0x141a4cfc0
namespace ns_hkbInternal_hks_CompilerFuncObject_compile {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0xae10];
    void* mae10; // +0xae10
    unsigned char mae18; // +0xae18
};

void hkbInternal_hks_runProtectedAndFixStack(void*, void (*)(), void*, int);
void hkbInternal_hks_CompilerFuncInner();

void hkbInternal_hks_CompilerFuncObject_compile(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    tmp.m0 = &apArg1->mae18;
    tmp.m8 = apArg1->mae10;
    hkbInternal_hks_runProtectedAndFixStack(apArg2, hkbInternal_hks_CompilerFuncInner, &tmp, 1);
}
}   // namespace ns_hkbInternal_hks_CompilerFuncObject_compile

// @f4 0x141a4d000
namespace ns_hkbInternal_hks_Visitor_Node_contains {
struct TreeNode
{
    uint64_t key;
    TreeNode* left;
    TreeNode* right;
};

bool hkbInternal_hks_Visitor_Node_contains(TreeNode* node, uint64_t key)
{
    for (;;)
    {
        uint64_t nodeKey = node->key;
        if (key < nodeKey)
        {
            TreeNode* left = node->left;
            if (left != 0)
            {
                node = left;
                continue;
            }
        }
        if (key > nodeKey)
        {
            TreeNode* right = node->right;
            if (right != 0)
            {
                node = right;
                continue;
            }
        }
        break;
    }
    return key == node->key;
}
}   // namespace ns_hkbInternal_hks_Visitor_Node_contains

// @f4 0x141a4d040
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_copyOut {
struct HksDynVecCopy {
    struct Block {
        uint32_t items[256];
        uint32_t* begin;
        Block* next;
        Block* prev;
    };

    void* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    uint32_t* cur;
    uint32_t* end;
    uint32_t size;
    uint32_t capacity;

    void copyOut(uint32_t* dst, size_t maxCount);
};

// src: PC_PDB_2019 0x141a4d040
void HksDynVecCopy::copyOut(uint32_t* dst, size_t) {
    uint32_t total = size;
    Block* blk = firstBlock;
    uint32_t copied = 0;
    while (total - copied > 256U) {
        memcpy(&dst[copied], blk->begin, 256U * sizeof(uint32_t));
        blk = blk->next;
        copied += 256U;
    }
    memcpy(&dst[copied], blk->begin, static_cast<size_t>(total - copied) * sizeof(uint32_t));
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_copyOut

// @f4 0x141a4d1e0
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_copyOut {
namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        unsigned int t;
        union
        {
            void*  ptr;
            double number;
        } v;
    };

    namespace hks
    {
        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T     m_data[N];
                T*    m_items;
                Node* m_next;
                Node* m_prev;
            };

            // Copies all elements to dst, one node at a time.
            // src: PC_PDB_2019 0x141a4d1e0
            void copyOut(T* dst, unsigned __int64 dstSize)
            {
                unsigned int size = m_size;
                Node* node = m_firstNode;
                unsigned int i = 0;
                for (; size - i > N; i += N)
                {
                    memcpy(dst + i, node->m_items, N * sizeof(T));
                    node = node->m_next;
                }
                memcpy(dst + i, node->m_items, (size - i) * sizeof(T));
            }

            lua_State* m_state;
            Node       m_stackNode;
            Node*      m_firstNode;
            Node*      m_currentNode;
            T*         m_bufferCurrentPlace;
            T*         m_bufferNextPlace;
            unsigned   m_size;
            unsigned   m_storageSize;
        };

        template void HksDynamicVector<HksObject, 32, 2>::copyOut(HksObject* dst, unsigned __int64 dstSize);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_copyOut

// @f4 0x141a4d2e0
namespace ns_hkbInternal_hks_HksDynamicVector_copyOut_hkbInternal_hks_Method_LocalInfo_u_int64 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        struct InternString;

        class Method
        {
        public:
            struct LocalInfo
            {
                InternString* m_name;
                int           m_startPc;
                int           m_endPc;
            };
        };
    }

    namespace hks
    {
        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Node
            {
                T     m_data[N];
                T*    m_items;
                Node* m_next;
                Node* m_prev;
            };

            // Copies all elements to dst, one node at a time.
            // src: PC_PDB_2019 0x141a4d2e0
            void copyOut(T* dst, unsigned __int64 dstSize)
            {
                unsigned int size = m_size;
                Node* node = m_firstNode;
                unsigned int i = 0;
                for (; size - i > N; i += N)
                {
                    memcpy(dst + i, node->m_items, N * sizeof(T));
                    node = node->m_next;
                }
                memcpy(dst + i, node->m_items, (size - i) * sizeof(T));
            }

            lua_State* m_state;
            Node       m_stackNode;
            Node*      m_firstNode;
            Node*      m_currentNode;
            T*         m_bufferCurrentPlace;
            T*         m_bufferNextPlace;
            unsigned   m_size;
            unsigned   m_storageSize;
        };

        template void HksDynamicVector<Method::LocalInfo, 16, 2>::copyOut(Method::LocalInfo* dst, unsigned __int64 dstSize);
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_copyOut_hkbInternal_hks_Method_LocalInfo_u_int64

// @f4 0x141a4d3e0
namespace ns_hkbInternal_hks_HksDynamicVector_copyOut_hkbInternal_hksInstruction_u_int64 {
struct HksDynVecCopy {
    struct Block {
        uint32_t items[256];
        uint32_t* begin;
        Block* next;
        Block* prev;
    };

    void* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    uint32_t* cur;
    uint32_t* end;
    uint32_t size;
    uint32_t capacity;

    void copyOut(uint32_t* dst, size_t maxCount);
};

// src: PC_PDB_2019 0x141a4d3e0
void HksDynVecCopy::copyOut(uint32_t* dst, size_t) {
    uint32_t total = size;
    Block* blk = firstBlock;
    uint32_t copied = 0;
    while (total - copied > 256U) {
        memcpy(&dst[copied], blk->begin, 256U * sizeof(uint32_t));
        blk = blk->next;
        copied += 256U;
    }
    memcpy(&dst[copied], blk->begin, static_cast<size_t>(total - copied) * sizeof(uint32_t));
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_copyOut_hkbInternal_hksInstruction_u_int64

// @f4 0x141a4d590
namespace ns_hkbInternal_hks_HashTable_countArrayKeys {
// src: PC_PDB_2019 0x141a4d590
namespace hkbInternal { namespace hks {

struct HksObject
{
    unsigned int t;
    unsigned int pad;
    void* v;
};

inline bool hks_obj_isnil(HksObject obj) { return (obj.t & 0xf) == 0; }

struct HashTable
{
    char pad[0x28];
    HksObject* m_array;          // +0x28
    unsigned int m_arraySize;    // +0x30
protected:
    unsigned int countArrayKeys(unsigned int* const slicedIntCount);
};

unsigned int HashTable::countArrayKeys(unsigned int* const slicedIntCount)
{
    unsigned int lg;
    unsigned int ttlg;
    unsigned int ause = 0;
    unsigned int i = 1;
    for (lg = 0, ttlg = 1; lg < 24; lg++, ttlg *= 2)
    {
        unsigned int lc = 0;
        unsigned int lim = ttlg;
        if (lim > m_arraySize)
        {
            lim = m_arraySize;
            if (i > lim)
                break;
        }
        for (; i <= lim; i++)
        {
            if (!hks_obj_isnil(m_array[i - 1]))
                lc++;
        }
        slicedIntCount[lg] += lc;
        ause += lc;
    }
    return ause;
}

} }
}   // namespace ns_hkbInternal_hks_HashTable_countArrayKeys

// @f4 0x141a4d710
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_decrement {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x4];
};

struct HksDynVec {
    struct Block {
        Elem items[256];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4d710
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 256) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 255;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 255 == p) {
        cur = p - 1;
        end = prev->begin + 255;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 256;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_decrement

// @f4 0x141a4d880
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x658];
};

struct HksDynVec {
    struct Block {
        Elem items[4];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4d880
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 1) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal

// @f4 0x141a4d9f0
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_2 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x4];
};

struct HksDynVec {
    struct Block {
        Elem items[256];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4d9f0
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 256) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 255;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 255 == p) {
        cur = p - 1;
        end = prev->begin + 255;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 256;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_2

// @f4 0x141a4db60
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_3 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x10];
};

struct HksDynVec {
    struct Block {
        Elem items[16];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4db60
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 16) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 15;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 15 == p) {
        cur = p - 1;
        end = prev->begin + 15;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 16;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_3

// @f4 0x141a4dcc0
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_4 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x110];
};

struct HksDynVec {
    struct Block {
        Elem items[4];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4dcc0
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_4

// @f4 0x141a4de30
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_5 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x70];
};

struct HksDynVec {
    struct Block {
        Elem items[4];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4de30
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_5

// @f4 0x141a4df90
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_6 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x70];
};

struct HksDynVec {
    struct Block {
        Elem items[8];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4df90
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 8) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 7;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 7 == p) {
        cur = p - 1;
        end = prev->begin + 7;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 8;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_6

// @f4 0x141a4e0f0
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x158];
};

struct HksDynVec {
    struct Block {
        Elem items[4];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e0f0
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_7

// @f4 0x141a4e260
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_8 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x1e10];
};

struct HksDynVec {
    struct Block {
        Elem items[4];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e260
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 4) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_8

// @f4 0x141a4e3d0
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_9 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x18];
};

struct HksDynVec {
    struct Block {
        Elem items[4];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e3d0
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_9

// @f4 0x141a4e510
namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_10 {
namespace hkbInternal {
namespace hks {

enum AllocTypes {
    ALLOC_33 = 0x21
};

struct MemoryManager {
    void release(void* ptr, size_t size, AllocTypes type);
};

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x10];
    hks::MemoryManager* memMgr;
};

}  // namespace hkbInternal

struct Elem {
    uint8_t data[0x18];
};

struct HksDynVec {
    struct Block {
        Elem items[4];
        Elem* begin;
        Block* next;
        Block* prev;
    };

    hkbInternal::lua_State* state;
    Block inlineBlock;
    Block* firstBlock;
    Block* curBlock;
    Elem* cur;
    Elem* end;
    uint32_t size;
    uint32_t capacity;

    void decrement();
};

// src: PC_PDB_2019 0x141a4e510
void HksDynVec::decrement() {
    Block* blk = curBlock;
    Elem* p = cur;
    Elem* base = blk->begin;
    if (p > base && p < base + 4) {
        --end;
        --size;
        cur = p - 1;
        return;
    }
    if (p == base) {
        Block* prev = blk->prev;
        if (prev) {
            Elem* prevEnd = prev->begin + 3;
            --end;
            --size;
            cur = prevEnd;
        } else {
            --end;
            --size;
            cur = 0;
        }
        return;
    }
    Block* prev = blk->prev;
    if (prev && prev->begin + 3 == p) {
        cur = p - 1;
        end = prev->begin + 3;
        uint32_t count = 0;
        Block* tail = curBlock;
        while (tail && count < 2) {
            tail = tail->next;
            ++count;
        }
        if (tail) {
            tail->prev->next = 0;
            state->memMgr->release(tail, sizeof(Block), hkbInternal::hks::ALLOC_33);
            capacity -= 4;
        }
        curBlock = curBlock->prev;
    }
    --size;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal_10

// @f4 0x141a4e660
namespace ns_hkbInternal_hks_GarbageCollector_decrementCheckIncrement {
// src: PC_PDB_2019 0x141a4e660

namespace hkbInternal
{
namespace hks
{

struct VisitData_Header
{
};

// The collector hands its remaining steps to the visitor; only what this check touches is
// declared here.
class GarbageCollector
{
public:
    void decrementCheckIncrement(int amount, VisitData_Header* endOfVisitDataList);

private:
    __declspec(noreturn) void yield(VisitData_Header* endOfVisitDataList);

    int m_target;     // 0x00
    int m_stepsLeft;  // 0x04
    int m_stepLimit;  // 0x08
};

void GarbageCollector::decrementCheckIncrement(int amount, VisitData_Header* endOfVisitDataList)
{
    int newValue = m_stepsLeft - amount;
    if (newValue < m_target)
        yield(endOfVisitDataList);

    m_stepsLeft = newValue;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_GarbageCollector_decrementCheckIncrement

// @f4 0x141a4e6b0
namespace ns_hkbInternal_hks_FrequencyProfiler_destroy {
namespace hkbInternal {

struct lua_State;

namespace hks {

struct IProfiler {
    virtual ~IProfiler();
    virtual void destroy(lua_State* s) = 0;
};

struct FrequencyProfiler : IProfiler {
    virtual void destroy(lua_State* s);
};

// src: PC_PDB_2019 0x141a4e6b0
void FrequencyProfiler::destroy(lua_State* s) {}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_destroy

// @f4 0x141a4e6c0
namespace ns_hkbInternal_hks_GettableProfiler_destroy {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct Allocator
    {
        void (*release)(void* context, void* object, uint32_t size, uint32_t flags);
        void* context;
    };

    struct lua_State
    {
        uint8_t unknown000[0x10];
        Allocator* allocator;
    };

    namespace hks
    {
        class GettableProfiler
        {
        public:
            virtual void destroy(lua_State* state);
            uint8_t unknown008[8];
            void* slots[14];
        };
    }
}

void hkbInternal_hks_GettableProfiler_destroy(hkbInternal::hks::GettableProfiler* object, hkbInternal::lua_State* state)
{
    for (uint64_t index = 0; index != 14; ++index)
    {
        void*& slot = object->slots[index];
        if (slot != nullptr)
        {
            hkbInternal::Allocator* allocator = state->allocator;
            allocator->release(allocator->context, slot, 0x70, 0);
            slot = nullptr;
        }
    }
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_destroy

// @f4 0x141a4e720
namespace ns_hkbInternal_hks_Visitor_Node_destroy {
struct Self {
    uint64_t unk00;
    Self* first;
    Self* second;
};

struct Delegate {
    void (*unk00)(void* obj, void* target, uint32_t size, uint32_t flags);
    void* obj;
};

struct Arg {
    uint64_t unk00;
    uint64_t unk08;
    Delegate* delegate;
};

void hkbInternal_hks_Visitor_Node_destroy(Self* self, Arg* arg)
{
    if (self->first) {
        hkbInternal_hks_Visitor_Node_destroy(self->first, arg);
        self->first = 0;
    }
    if (self->second) {
        hkbInternal_hks_Visitor_Node_destroy(self->second, arg);
        self->second = 0;
    }
    Delegate* delegate = arg->delegate;
    delegate->unk00(delegate->obj, self, 0x18, 0);
}
}   // namespace ns_hkbInternal_hks_Visitor_Node_destroy

// @f4 0x141a4e780
namespace ns_hkbInternal_hks_GettableProfiler_NodeB_destroy {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Deallocator
{
    void (*deallocate)(void* context, void* node, uint32_t size, uint32_t flags);
    void* context;
};

struct LuaState
{
    uint8_t unknown000[0x10];
    Deallocator* deallocator;
};

struct NodeB
{
    void* nodes[14];
};

void hkbInternal_hks_GettableProfiler_NodeB_destroy(NodeB* object, LuaState* state)
{
    void** slot = object->nodes;
    uint64_t count = 14;
    do
    {
        void* node = *slot;
        if (node != NULL)
        {
            Deallocator* deallocator = state->deallocator;
            deallocator->deallocate(deallocator->context, node, 0x70, 0);
            *slot = NULL;
        }
        ++slot;
    } while (--count != 0);
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_NodeB_destroy

// @f4 0x141a4e7e0
namespace ns_hkbInternal_hks_HksDynamicVector_destructDecrement {
struct Object;

struct Object
{
    uint8_t pad0[0x1990];
    void* m1990; // +0x1990
};

void hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal(void*);
void hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal(void*);

void hkbInternal_hks_HksDynamicVector_destructDecrement(Object* apArg1)
{
    hkbInternal_hks_HksDynamicVector_dtor_hkbScriptInternal(apArg1->m1990);
    hkbInternal_hks_HksDynamicVector_decrement_hkbScriptInternal(apArg1);
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_destructDecrement

// @f4 0x141a4e840
namespace ns_hkbInternal_hks_FrequencyProfiler_dump {
typedef void (*Callback4V)(uint64_t, uint64_t, uint64_t, uint64_t);

void hkbInternal_hks_FrequencyProfiler_dump(int64_t argument1,uint64_t argument2,Callback4V UNRECOVERED_JUMPTABLE)
{
                     (*UNRECOVERED_JUMPTABLE)((uint64_t)(argument2), (uint64_t)("[%10llu] %s\n"), (uint64_t)(*(uint64_t *)(argument1 + 0x10)), (uint64_t)(*(uint64_t *)(argument1 + 8)));
  return;
}
}   // namespace ns_hkbInternal_hks_FrequencyProfiler_dump

// @f4 0x141a4e860
namespace ns_hkbInternal_hks_GettableProfiler_dump {
// src: PC_PDB_2019 0x141a4e860
// virtual void hkbInternal::hks::GettableProfiler::dump(lua_State* s, void (*log)(lua_State*, const char*, ...))
// (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): logs the profiler's total and name, then every
// non-zero entry of the operand type frequency table (object type x key type) with its metatable count.

namespace hkbInternal
{
    typedef unsigned __int64 hkUint64;

    // src: PC_PDB_2019 (hkbInternal::lua_State, opaque here)
    struct lua_State;

    // src: PC_PDB_2019 (hkbInternal::hksi_lua_typename)
    const char* hksi_lua_typename(lua_State* s, int t);

    namespace hks
    {
        // src: PC_PDB_2019 (hkbInternal::hks::IProfiler, reduced)
        class IProfiler
        {
        public:
            virtual ~IProfiler();
            virtual void VirtualSlot01();
            virtual void VirtualSlot02();
            virtual void dump(lua_State* s, void (*log)(lua_State*, const char*, ...)) = 0;
            // reasoned name: the count printed in front of the profiler's name
            virtual hkUint64 getCount() const;

            const char* m_name;     // 08
        };

        // src: PC_PDB_2019 (hkbInternal::hks::GettableProfiler)
        class GettableProfiler : public IProfiler
        {
        public:
            enum { NUM_TYPES = 14 };    // lua types from LUA_TNONE (-1)

            // src: PC_PDB_2019 (GettableProfiler::NodeA, reduced: counts per key type)
            struct NodeA
            {
                hkUint64 m_freq[NUM_TYPES];
            };

            // src: PC_PDB_2019 (GettableProfiler::NodeB: per object type, the key type table and the metatable count)
            struct NodeB
            {
                NodeA* m_children[NUM_TYPES];   // 00
                hkUint64 m_mtCount[NUM_TYPES];  // 70
            };

            virtual void dump(lua_State* s, void (*log)(lua_State*, const char*, ...));

            NodeB m_operandTypeFreq;    // 10
        };

        void GettableProfiler::dump(lua_State* s, void (*log)(lua_State*, const char*, ...))
        {
            log(s, "[%10llu] %s\n", getCount(), m_name);
            for (unsigned int i = 0; (int)i < NUM_TYPES; ++i)
            {
                if (m_operandTypeFreq.m_children[i])
                {
                    for (int j = 0; j < NUM_TYPES; ++j)
                    {
                        hkUint64 freq = m_operandTypeFreq.m_children[i]->m_freq[j];
                        if (freq)
                        {
                            log(s, "\t\t%s(#mt = %llu)[%s] (%llu)\n", hksi_lua_typename(s, (int)i - 1),
                                m_operandTypeFreq.m_mtCount[i], hksi_lua_typename(s, j - 1), freq);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_dump

// @f4 0x141a4e940
namespace ns_hkbInternal_hks_StructInst_ensureBackTableForArrayInsert {
struct Inner {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct Sub {
    uint8_t unk00[0x0c];
    uint32_t unk0c;
    uint8_t unk10[8];
    Inner* inner;
};

struct Context {
    uint8_t unk00[0x18];
    Sub* sub;
    uint8_t unk20[8];
    void* cachedResult;
};

struct Target {
    uint8_t unk00[0x60];
    uint32_t flag;
};

struct Holder {
    uint8_t unk00[0x58];
    Target target;
};

struct Arg2 {
    uint8_t unk00[0x10];
    Holder* holder;
};

struct Local {
    uint32_t unk00;
    void* result;
};

extern uint8_t string_1745;

void hkbInternal_hksi_luaL_error(Arg2* arg2, void* data, uint32_t arg5, void* inner);
void* hkbInternal_hks_HashTable_Create(Arg2* arg2, uint32_t arg3, uint32_t arg4);
void hkbInternal_hks_GarbageCollector_writeBarrier(Target* target, Context* context, Local* local);

void* hkbInternal_hks_StructInst_ensureBackTableForArrayInsert(Context* context, Arg2* arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5)
{
    void* result = context->cachedResult;
    if (result == 0) {
        Sub* sub = context->sub;
        if (sub->unk0c == 0)
            hkbInternal_hksi_luaL_error(arg2, &string_1745, arg5, &sub->inner->unk14);

        result = hkbInternal_hks_HashTable_Create(arg2, arg3, arg4);

        Local local;
        local.unk00 = 5;
        context->cachedResult = result;
        Holder* holder = arg2->holder;
        local.result = result;

        Target* target = &holder->target;
        if (target->flag == 1)
            hkbInternal_hks_GarbageCollector_writeBarrier(target, context, &local);
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_StructInst_ensureBackTableForArrayInsert

// @f4 0x141a4e9f0
namespace ns_hkbInternal_hks_StructInst_ensureBackTableForInsert {
extern unsigned char string_1747[];
extern unsigned char hkbInternal_hks_s_compilerTypeName_2[];
void hkbInternal_hks_GarbageCollector_writeBarrier(__int64, __int64, __int64);
void hkbInternal_hksi_luaL_error(__int64, __int64, __int64, __int64);
__int64 hkbInternal_hks_HashTable_Create(__int64, int, int);

__int64 hkbInternal_hks_StructInst_ensureBackTableForInsert(__int64 obj, __int64 obj2, int value, int value2, __int64 obj3)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value3;
    __int64 result = *(__int64*)((char*)obj + 0x28);
    if (result == 0) {
        ptr = *(__int64*)((char*)obj + 0x18);
        if (*(int*)((char*)ptr + 0xc) == (int)(unsigned int)result) {
            hkbInternal_hksi_luaL_error(obj2, (__int64)string_1747, *(__int64*)((char*)(__int64)hkbInternal_hks_s_compilerTypeName_2 + (__int64)((unsigned int)*(int*)obj3 & 15) * 8), *(__int64*)((char*)ptr + 0x18) + 20);
        }
        result = hkbInternal_hks_HashTable_Create(obj2, (unsigned int)value, (unsigned int)value2);
        locals.first = 5;
        *(__int64*)((char*)obj + 0x28) = result;
        ptr2 = *(__int64*)((char*)obj2 + 0x10);
        locals.third = result;
        ptr3 = ptr2 + 88;
        value3 = result;
        if (*(int*)((char*)ptr3 + 0x60) == 1) {
            hkbInternal_hks_GarbageCollector_writeBarrier(ptr3, obj, (__int64)&locals);
            result = value3;
        }
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_StructInst_ensureBackTableForInsert

// @f4 0x141a4eab0
namespace ns_hkbInternal_hks_StructInst_ensureBackTableForNumberInsert {
extern const char string_1748[];

namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad4;
    void* v;
};

struct lua_State;

int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

class GenericChunkHeader {
public:
    uint8_t pad00[0x10];
};

struct ChunkHeader : public GenericChunkHeader {
};

struct GarbageCollector {
    uint8_t pad00[0x60];
    uint32_t m_gcState;
    void writeBarrier(const GenericChunkHeader* obj, const HksObject* val);
};

struct HksGlobal {
    uint8_t pad00[0x58];
    GarbageCollector m_collector;
};

struct HashTable : public ChunkHeader {
    static HashTable* Create(lua_State* s, unsigned int arraySize, unsigned int hashSize);
    uint8_t pad10[72 - 16];
};

struct InternString {
    uint8_t pad00[0x14];
    char m_data[1];
};

struct StructDef {
    uint8_t pad00[0x0c];
    uint32_t m_flags;
    uint8_t pad10[0x18 - 0x10];
    InternString* m_name;
};

class StructInst : public ChunkHeader {
public:
    HashTable* ensureBackTableForNumberInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, float key);

    uint8_t pad10[8];
    StructDef* m_def;
    uint8_t pad20[8];
    HashTable* m_backTable;
};

}

struct lua_State : public hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

// src: PC_PDB_2019 0x141a4eab0
HashTable* StructInst::ensureBackTableForNumberInsert(lua_State* s, unsigned int arraySize, unsigned int hashSize, float key) {
    HashTable* result = m_backTable;
    unsigned int tableHashSize = hashSize;
    unsigned int tableArraySize = arraySize;
    lua_State* state = s;
    StructInst* self = this;

    if (result == nullptr) {
        if (m_def->m_flags == 0) {
            hksi_luaL_error(state, string_1748, (double)key, m_def->m_name->m_data);
        }
        HashTable* t = HashTable::Create(state, tableArraySize, tableHashSize);
        HksObject tk;
        tk.t = 5;
        self->m_backTable = t;
        tk.v = t;
        result = t;
        GarbageCollector* collector = &state->m_global->m_collector;
        if (collector->m_gcState == 1) {
            collector->writeBarrier(self, &tk);
        }
    }
    return result;
}

}
}
}   // namespace ns_hkbInternal_hks_StructInst_ensureBackTableForNumberInsert

// @f4 0x141a4eb60
namespace ns_hkbInternal_hks_StructInst_ensureBackTableForStringInsert {
extern unsigned char string_1746[];
void hkbInternal_hks_GarbageCollector_writeBarrier(__int64, __int64, __int64);
void hkbInternal_hksi_luaL_error(__int64, __int64, __int64, __int64);
__int64 hkbInternal_hks_HashTable_Create(__int64, int, int);

__int64 hkbInternal_hks_StructInst_ensureBackTableForStringInsert(__int64 obj, __int64 obj2, int value, int value2, __int64 value3)
{
    struct Locals {
        int first;
        int second;
        __int64 third;
    } locals;
    __int64 ptr;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 result = *(__int64*)((char*)obj + 0x28);
    if (result == 0) {
        ptr = *(__int64*)((char*)obj + 0x18);
        if (*(int*)((char*)ptr + 0xc) == (int)(unsigned int)result) {
            hkbInternal_hksi_luaL_error(obj2, (__int64)string_1746, value3 + 20, *(__int64*)((char*)ptr + 0x18) + 20);
        }
        result = hkbInternal_hks_HashTable_Create(obj2, (unsigned int)value, (unsigned int)value2);
        locals.first = 5;
        *(__int64*)((char*)obj + 0x28) = result;
        ptr2 = *(__int64*)((char*)obj2 + 0x10);
        locals.third = result;
        ptr3 = ptr2 + 88;
        value4 = result;
        if (*(int*)((char*)ptr3 + 0x60) == 1) {
            hkbInternal_hks_GarbageCollector_writeBarrier(ptr3, obj, (__int64)&locals);
            result = value4;
        }
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_StructInst_ensureBackTableForStringInsert

// @f4 0x141a4ec90
namespace ns_hkbInternal_hks_StringTable_findItem {
namespace hkbInternal {
namespace hks {

class InternString {
public:
    unsigned __int64 m_flags;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];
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
    int m_gcState;
};

class StringPinner;

}

struct lua_State {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    hks::HksGlobal* m_global;
};

namespace hks {

class StringTable {
public:
    InternString** m_data;
    unsigned int m_count;
    unsigned int m_mask;
    StringPinner* m_pinnedStrings;

private:
    InternString* findItem(lua_State* s, const char* data, unsigned __int64 length, unsigned int hash);
};

// src: PC_PDB_2019 0x141a4ec90
InternString* StringTable::findItem(lua_State* s, const char* data, unsigned __int64 length, unsigned int hash)
{
    unsigned int idx = hash;
    for (InternString* item = m_data[idx & m_mask]; item; item = m_data[++idx & m_mask]) {
        if (item->m_hash != hash || (item->m_lengthbits & 0x3fffffffffffffffULL) != length)
            continue;
        if (length != 0) {
            bool equal = true;
            unsigned __int64 i = 0;
            do {
                // Q14: loop-invariant m_hash check prevents IV strength reduction on the byte loop
                // and is folded away afterwards against the outer check.
                if (item->m_hash != hash || data[i] != item->m_data[i]) {
                    equal = false;
                    break;
                }
                ++i;
            } while (i < length);
            if (!equal)
                continue;
        }
        // Q14: taking the field address coalesces the GC state load into ecx instead of edx.
        int* gcState = &s->m_global->m_gcState;
        if (*gcState == 2 || *gcState == 3 || *gcState == 4) {
            if (!(item->m_lengthbits & 0x8000000000000000ULL))
                item->m_flags |= 1;
        }
        return item;
    }
    return 0;
}

}
}
}   // namespace ns_hkbInternal_hks_StringTable_findItem

// @f4 0x141a4ed60
namespace ns_hkbInternal_hks_StructProto_findSlot_hkbInternal_lua_State_hkbInternal_hks_Metamethod {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct InternString { char unk00[0x38]; };
extern InternString hkbInternal_hks_StaticStringCache_s_strings[];
enum Metamethod { MM0 };
struct StructSlot
{
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
};
struct StructProto
{
    unsigned long long m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    InternString* m_name;
    StructSlot m_slots[1];
    const StructSlot* findSlot(lua_State* s, Metamethod m) const;
};
// src: PC_PDB_2019 0x141a4ed60
const StructSlot* StructProto::findSlot(lua_State* s, Metamethod m) const
{
    const InternString* name = &hkbInternal_hks_StaticStringCache_s_strings[m];
    for (unsigned long long i = 0; i < m_slotsSize; ++i)
    {
        if (m_slots[i].m_name == name)
            return &m_slots[i];
    }
    return 0;
}
}}
}   // namespace ns_hkbInternal_hks_StructProto_findSlot_hkbInternal_lua_State_hkbInternal_hks_Metamethod

// @f4 0x141a4edb0
namespace ns_hkbInternal_hks_StructProto_findSlot_hkbInternal_hks_InternString {
uint64_t * hkbInternal_hks_StructProto_findSlot_hkbInternal_hks_InternString(uint64_t *argument1,uint64_t argument2)
{
  uint64_t value1;
  uint64_t *value2;

  value1 = 0;
  if (*argument1 != 0) {
    value2 = argument1 + 4;
    do {
      if (*value2 == argument2) {
        return argument1 + value1 * 3 + 4;
      }
      value1 = value1 + 1;
      value2 = value2 + 3;
    } while (value1 < *argument1);
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_hkbInternal_hks_StructProto_findSlot_hkbInternal_hks_InternString

// @f4 0x141a4edf0
namespace ns_hkbInternal_hks_Method_fixLineInfoPointer {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    uint8_t pad18[0x30];
    unsigned char m48; // +0x48
};


void* hkbInternal_hks_Method_fixLineInfoPointer(Object* apArg1)
{
    apArg1->m10 = &apArg1->m48;
    return &apArg1->m48;
}
}   // namespace ns_hkbInternal_hks_Method_fixLineInfoPointer

// @f4 0x141a4ee00
namespace ns_hkbInternal_hks_Method_fixLocalInfoPointer {
struct hkbInternal_hks_Method_fixLocalInfoPointer_Object
{
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint8_t unknown00c[0x34];
    uint64_t unknown040;
};

void hkbInternal_hks_Method_fixLocalInfoPointer(hkbInternal_hks_Method_fixLocalInfoPointer_Object* object)
{
    uint64_t offset = object->unknown008;
    offset += 0x12;
    object->unknown040 = (uint64_t)object + offset * 4;
}
}   // namespace ns_hkbInternal_hks_Method_fixLocalInfoPointer

// @f4 0x141a4ee10
namespace ns_hkbInternal_hks_Method_fixUpvalInfoPointer {
void hkbInternal_hks_Method_fixUpvalInfoPointer(int64_t argument1)
{
  *(uint64_t *)(argument1 + 0x20) =
       argument1 + ((uint64_t)*(uint32_t *)(argument1 + 8) + (uint64_t)*(uint32_t *)(argument1 + 0x38) * 4 +
                 0x12) * 4;
  return;
}
}   // namespace ns_hkbInternal_hks_Method_fixUpvalInfoPointer

// @f4 0x141a4ee30
namespace ns_hkbInternal_hks_MemoryManager_freeExternal {
struct CallbackObject
{
    void* unk00;
    void* unk08;
};

void hkbInternal_hks_MemoryManager_freeExternal(CallbackObject* object, void* arg2, void* arg3)
{
    void (*fn)(void*, void*, void*, int) = (void (*)(void*, void*, void*, int))object->unk00;
    fn(object->unk08, arg2, arg3, 0);
}
}   // namespace ns_hkbInternal_hks_MemoryManager_freeExternal

// @f4 0x141a4ee40
namespace ns_hkbInternal_hks_freeMemoryExternal {
struct CallbackHolder
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct CallbackTarget
{
    void (*fn)(void* context, void* arg1, void* arg2, void* arg3);
    void* context;
};

void hkbInternal_hks_freeMemoryExternal(CallbackHolder* holder, void* arg1, void* arg2)
{
    CallbackTarget* target = (CallbackTarget*)holder->unk10;
    target->fn(target->context, arg1, arg2, 0);
}
}   // namespace ns_hkbInternal_hks_freeMemoryExternal

// @f4 0x141a4ee50
namespace ns_hkbInternal_hks_freeMemoryNoHeader {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_MemoryManager_release(void*);

void hkbInternal_hks_freeMemoryNoHeader(Object* apArg1)
{
    hkbInternal_hks_MemoryManager_release(apArg1->m10);
}
}   // namespace ns_hkbInternal_hks_freeMemoryNoHeader

// @f4 0x141a4ee60
namespace ns_hkbInternal_hks_freeNoSweeper {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_MemoryManager_release(void*);

void hkbInternal_hks_freeNoSweeper(Object* apArg1)
{
    hkbInternal_hks_MemoryManager_release(apArg1->m10);
}
}   // namespace ns_hkbInternal_hks_freeNoSweeper

// @f4 0x141a4ee70
namespace ns_frexp {
float frexp_float_int(float _X, int * _Y)
{
    double result = frexp((double)_X, _Y);
    return (float)result;
}
}   // namespace ns_frexp

// @f4 0x141a4ee90
namespace ns_hkbInternal_hks_CallStack_functionReturn_hkbInternal_lua_State_int_hkbInternal_HksObject_bool {
// src: PC_PDB_2019 0x141a4ee90

namespace hkbInternal {

struct HksValue {
    uint64_t u;
};

struct HksObject {
    uint32_t t;
    HksValue v;
};

struct lua_State;

namespace hks {

struct ApiStack {
    HksObject* m_top;    // +0x00
    HksObject* m_base;   // +0x08
};

struct ActivationRecord {
    HksObject* m_result;  // +0x00
    int32_t    m_flags;   // +0x08
    int32_t    m_pad;     // +0x0c
    int16_t    m_type;    // +0x10
    int16_t    m_numArgs; // +0x12
    int32_t    m_numRet;  // +0x14
};                        // size 0x18

struct CallStack {
    void*             m_records;           // +0x00
    void*             m_lastrecord;        // +0x08
    ActivationRecord* m_current;           // +0x10
    const void*       m_current_lua_pc;    // +0x18
    const void*       m_hook_return_addr;  // +0x20
    int               m_hook_level;        // +0x28

    HksObject* functionReturn(lua_State* s, int numReturnValues,
                              HksObject* results, bool restoreTop);
};                                          // size 48

} // namespace hks

struct ChunkHeader {
    uint64_t m_tag;   // +0x00
    uint64_t m_size;  // +0x08
};

struct HksGlobal;

struct lua_State {
    ChunkHeader        m_header;     // +0x00
    HksGlobal*         m_global;     // +0x10
    hks::CallStack     m_callStack;  // +0x18 (48 bytes) -> +0x48
    hks::ApiStack      m_apistack;   // +0x48
};

} // namespace hkbInternal

hkbInternal::HksObject* hkbInternal::hks::CallStack::functionReturn(
        hkbInternal::lua_State* s, int numReturnValues,
        hkbInternal::HksObject* results, bool restoreTop) {

    hks::ActivationRecord* cur = this->m_current;

    uint32_t avail = (uint32_t)(s->m_apistack.m_top - results);
    uint32_t count = (uint32_t)numReturnValues;
    if (avail < count)
        count = avail;

    uint32_t numRet = (uint32_t)cur->m_numRet;
    uint32_t total = numRet;
    if (count < numRet)
        total = count;

    HksObject* dest = s->m_apistack.m_base - (cur->m_numArgs + 1);

    for (uint32_t i = 0; i < total; ++i)
        dest[i] = results[i];

    HksObject* resultPtr = cur->m_result;
    void* p = 0;
    if (restoreTop)
        p = *(void**)((char*)resultPtr - 8);

    HksObject* clearEnd;
    if ((int)numRet != -1) {
        if (restoreTop) {
            uint16_t off = *(uint16_t*)((char*)p + 0x31);
            clearEnd = resultPtr + ((long long)off + cur->m_numArgs);
        } else {
            clearEnd = dest + numRet;
        }
        HksObject* clearStart = dest + total;
        while (clearStart < clearEnd) {
            clearStart->t = 0;
            ++clearStart;
        }
    } else {
        clearEnd = dest + total;
    }

    s->m_apistack.m_top = clearEnd;
    s->m_apistack.m_base = resultPtr;
    this->m_current = cur - 1;

    return resultPtr;
}
}   // namespace ns_hkbInternal_hks_CallStack_functionReturn_hkbInternal_lua_State_int_hkbInternal_HksObject_bool

// @f4 0x141a4efa0
namespace ns_hkbInternal_hks_CallStack_functionReturn_hkbScriptInternal {
// 0x141a4efa0

struct Slot16 {
    uint64_t lo;
    uint64_t hi;
};

struct CallInfo {
    Slot16* base;
    void* savedPc;
    uint16_t pad10;
    int16_t extra;
    uint32_t nresults;
};

struct State {
    char pad00[0x10];
    CallInfo* ci;
};

struct Stack {
    char pad00[0x48];
    Slot16* top;
    Slot16* base;
};

#pragma pack(push, 1)
struct Closure {
    char pad00[0x31];
    uint16_t maxStack;
};
#pragma pack(pop)

extern "C" Slot16* hkbInternal_hks_CallStack_functionReturn(State* state, Stack* stack, uint32_t maxCount, Slot16* src, bool hasClosure, Closure** outClosure, void** outPc) {
    CallInfo* ci = state->ci;
    uint32_t nresults = ci->nresults;
    uint32_t avail = static_cast<uint32_t>(stack->top - src);
    uint32_t count = avail < maxCount ? avail : maxCount;
    uint32_t toCopy = count < nresults ? count : nresults;

    Slot16* dst = stack->base - (ci->extra + 1);
    for (uint32_t i = 0; i < toCopy; ++i) {
        dst[i] = src[i];
    }

    Slot16* oldBase = ci->base;
    Closure* cl = nullptr;
    if (hasClosure) {
        cl = *reinterpret_cast<Closure**>(reinterpret_cast<char*>(oldBase) - 8);
    }

    Slot16* newTop;
    if (nresults != 0xffffffffu) {
        if (hasClosure) {
            newTop = oldBase + (static_cast<uint64_t>(cl->maxStack) + static_cast<int64_t>(ci->extra));
        } else {
            newTop = dst + nresults;
        }
        for (Slot16* p = dst + toCopy; p < newTop; ++p) {
            *reinterpret_cast<uint32_t*>(p) = 0;
        }
    } else {
        newTop = dst + toCopy;
    }

    *outClosure = cl;
    *outPc = ci->savedPc;
    stack->base = oldBase;
    stack->top = newTop;
    state->ci = ci - 1;
    return oldBase;
}
}   // namespace ns_hkbInternal_hks_CallStack_functionReturn_hkbScriptInternal

// @f4 0x141a4f0e0
namespace ns_hkbInternal_hks_CompilerFuncObject_getAcceptor {
namespace hkbInternal {
class HksCompilerSettings { public: size_t getStripSize() const; };
namespace hks {
class CompilerParseAcceptor { public: uint64_t a; };
struct CompilerFuncArg { HksCompilerSettings* m_settings; };
class CompilerFuncObject {
public:
    CompilerParseAcceptor* getAcceptor(CompilerFuncArg* p);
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
    CompilerParseAcceptor m_acceptor;          // e8
    CompilerParseAcceptor* GetStrippedAcceptor() { return reinterpret_cast<CompilerParseAcceptor*>(reinterpret_cast<char*>(this) + 0x9408); }   // stripped-bytecode acceptor at +0x9408 (intervening layout omitted)
};
}}

// src: PC_PDB_2019 0x141a4f0e0
hkbInternal::hks::CompilerParseAcceptor* hkbInternal::hks::CompilerFuncObject::getAcceptor(CompilerFuncArg* p) {
    return p->m_settings->getStripSize() ? GetStrippedAcceptor() : &m_acceptor;
}
}   // namespace ns_hkbInternal_hks_CompilerFuncObject_getAcceptor

// @f4 0x141a4f200
namespace ns_hkbInternal_hks_StructInst_getArrayValue {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct HksObject
    {
        uint64_t value0;
        uint64_t value1;
    };

    namespace hks
    {
        struct HashTable
        {
            HksObject getArrayValue(int index) const;
        };

        struct StructInst
        {
            uint8_t unknown000[0x28];
            HashTable* hashtable;

            HksObject getArrayValue(int index) const;
        };
    }
}

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

hkbInternal::HksObject hkbInternal::hks::StructInst::getArrayValue(int index) const
{
    HashTable* table = this->hashtable;
    if (table)
        return table->getArrayValue(index);
    return hkbInternal_hks_NilValue;
}
}   // namespace ns_hkbInternal_hks_StructInst_getArrayValue

// @f4 0x141a4f240
namespace ns_hkbInternal_hks_StructInst_getAsRegister {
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
        class InternString;

        struct StructSlot
        {
            InternString* m_name;
            unsigned short m_protoIndex;
            unsigned char m_type;
            int m_specialSlot;
            unsigned char m_slotIndex;
            unsigned char m_slotPosIndex;
        };

        inline HksObject makeObject(unsigned int t, HksValue v)
        {
            HksObject o;
            o.t = t;
            o.v = v;
            return o;
        }

        class StructInst
        {
        public:
            HksObject getAsRegister(const StructSlot* slot) const;

            void* m_next;
            size_t m_flags;
            HksValue m_slotStorage[1];
        };

        // The slot's value as a register: its payload plus the type tag packed (one byte per slot) in the slot group's first word.
        // src: PC_PDB_2019 0x141a4f240
        HksObject StructInst::getAsRegister(const StructSlot* slot) const
        {
            const size_t pos = slot->m_slotPosIndex;
            return makeObject(reinterpret_cast<const unsigned char*>(&m_slotStorage[pos & ~size_t(7)])[pos & 7] & 0xf, m_slotStorage[pos]);
        }
    }
}
}   // namespace ns_hkbInternal_hks_StructInst_getAsRegister

// @f4 0x141a4f2b0
namespace ns_hkbInternal_hks_StructInst_getByNumber {
namespace hkbInternal {

struct HksValue {
    uint64_t bits;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

class HashTable {
public:
    HksObject getByNumber(float key) const;
};

class StructInst {
public:
    HksObject getByNumber(float key) const;
};

}  // namespace hks

}  // namespace hkbInternal

extern hkbInternal::HksObject hkbInternal_hks_NilValue;

// src: PC_PDB_2019 0x141a4f2b0
hkbInternal::HksObject hkbInternal::hks::StructInst::getByNumber(float key) const {
    HashTable* table = *reinterpret_cast<HashTable* const*>(reinterpret_cast<const char*>(this) + 0x28);
    if (table) {
        return table->getByNumber(key);
    }
    return hkbInternal_hks_NilValue;
}
}   // namespace ns_hkbInternal_hks_StructInst_getByNumber

// @f4 0x141a4f2f0
namespace ns_hkbInternal_hks_StructInst_getByString {
namespace hkbInternal
{
namespace hks
{
class InternString;
class StructInst;
class HashTable;
}

union HksValue
{
    hks::HashTable* table;
    void* ptr;
    hks::InternString* str;
    hks::StructInst* tstruct;
    float number;
    int boolean;
};

struct HksObject
{
    unsigned int t;
    HksValue v;

    // Q14: returning through a helper local keeps the tag write/qword reload on the stack slot
    static HksObject make(unsigned int type, HksValue value)
    {
        HksObject obj;
        obj.t = type;
        obj.v = value;
        return obj;
    }
};

extern const HksObject hkbInternal_hks_NilValue;

namespace hks
{
struct ChunkHeader
{
    unsigned __int64 m_flags;
    ChunkHeader* m_next;
};

struct StructSlot
{
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char unk0B;
    unsigned int m_specialSlot;
    unsigned char m_slotIndex;
    unsigned char m_slotPosIndex;
    unsigned short unk12;
    unsigned int unk14;
};

struct StructProto
{
    unsigned __int64 m_slotsSize;
    int m_hasMeta;
    int m_hasBacking;
    int m_isForward;
    unsigned short m_protoIndex;
    unsigned short unk16;
    InternString* m_name;
    StructSlot m_slots[1];

    // Q14: taking HksObject by value produces the entry-block 16-byte SSE copy and stack reload
    const StructSlot* findSlot(HksObject key) const
    {
        for (unsigned __int64 i = 0; i < m_slotsSize; ++i)
        {
            if (m_slots[i].m_name == key.v.str)
                return &m_slots[i];
        }
        return 0;
    }
};

class HashTable
{
public:
    HksObject getByString(HksObject key) const;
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

    // Q14: 32-bit offset parameter widened in the block-mask expression matches the game's
    // register allocation (proto=r10, this=r11, key=rdi) and bit-mask addressing
    unsigned int getValueTypePosOffset(unsigned int offset) const
    {
        return reinterpret_cast<const unsigned char*>(&m_slotStorage[offset & ~7ull])[offset & 7] & 0xf;
    }

    HksObject getByString(HksObject key) const;

    HksValue m_slotStorage[2];
};

// src: PC_PDB_2019 0x141a4f2f0
HksObject StructInst::getByString(HksObject key) const
{
    const StructSlot* slot = getProto()->findSlot(key);
    if (slot)
    {
        // Q14: reading slot->m_slotPosIndex directly in both arguments preserves CSE and regalloc
        return HksObject::make(getValueTypePosOffset(slot->m_slotPosIndex), m_slotStorage[slot->m_slotPosIndex]);
    }
    if (getBackTable())
        return getBackTable()->getByString(key);
    return hkbInternal_hks_NilValue;
}
}
}
}   // namespace ns_hkbInternal_hks_StructInst_getByString

// @f4 0x141a4f3f0
namespace ns_hkbInternal_hks_CodeGenerator_getCompiledFunction {
struct Object;

struct Object
{
    uint8_t pad0[0x7df0];
    void* m7df0; // +0x7df0
};


void* hkbInternal_hks_CodeGenerator_getCompiledFunction(Object* apArg1)
{
    return apArg1->m7df0;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getCompiledFunction

// @f4 0x141a4f400
namespace ns_hkbInternal_hks_getCompilerTypeName {
// src: PC_PDB_2019 0x141a4f400
//
// hks::getCompilerTypeName: the compiler keeps one name per type code in a table
// of pointers, so the name is the table entry for the code.

extern const char* const hkbInternal_hks_s_compilerTypeName_2[];

namespace hkbInternal
{
namespace hks
{
const char* getCompilerTypeName(int t);
}

const char* hks::getCompilerTypeName(int t)
{
	const char* const* pNames = hkbInternal_hks_s_compilerTypeName_2;
	return pNames[t];
}
}
}   // namespace ns_hkbInternal_hks_getCompilerTypeName

// @f4 0x141a4f410
namespace ns_hkbInternal_hks_Breakpoint_getCoroutine {
struct Object;

struct Object
{
    uint8_t pad0[0x410];
    void* m410; // +0x410
};


void* hkbInternal_hks_Breakpoint_getCoroutine(Object* apArg1)
{
    return apArg1->m410;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_getCoroutine

// @f4 0x141a4f420
namespace ns_hkbInternal_hks_StringTable_getCount {
// src: PC_PDB_2019 0x141a4f420  unsigned int hkbInternal::hks::StringTable::getCount() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkbInternal_hks_StringTable_getCount() const;
};

int hkArrayBase::hkbInternal_hks_StringTable_getCount() const
{
    return size;
}
}   // namespace ns_hkbInternal_hks_StringTable_getCount

// @f4 0x141a4f430
namespace ns_hkbInternal_hks_CallStack_getCurrentFunction {
// src: REASONED 0x141a4f430
//
// No name for this address survived in the symbol data. It reads as the allocator-side helper
// that turns the element data pointer of the array at +0x50 of its argument back into the block
// header the memory manager keeps in front of that data.

// The block header the memory manager puts in front of an array's element data.
struct AllocationHeader
{
    unsigned __int64 m_flags;      // 0x00
    unsigned __int64 m_size;       // 0x08
};

// The array whose element data the helper is given: the allocator state sits at +0x50 of it.
class ElementArray
{
public:
    unsigned char m_state[0x50];   // the owner's state before the allocator
    void* m_pData;                 // 0x50
};

// The header of the block the array's element data was allocated in.
AllocationHeader* hkbInternal_hks_CallStack_getCurrentFunction(const void* apUnused, const ElementArray* apArray)
{
    return (AllocationHeader*)((char*)apArray->m_pData - 0x10);
}
}   // namespace ns_hkbInternal_hks_CallStack_getCurrentFunction

// @f4 0x141a4f440
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentLine {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};


int hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentLine(Object* apArg1)
{
    return apArg1->m20->m58->m4;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentLine

// @f4 0x141a4f450
namespace ns_hkbInternal_hks_CallStack_getCurrentLuaFunction {
// src: PC_PDB_2019 0x141a4f450
// The helper has no name in the development build's symbols; it returns the
// pointer stored just before the end of the array the caller holds.

struct ArrayEndHolder
{
    unsigned char m_state[0x50];    // 0x00
    void** m_end;                   // 0x50
};

extern "C" void* hkbInternal_hks_CallStack_getCurrentLuaFunction(void* owner, const ArrayEndHolder* holder)
{
    return holder->m_end[-1];
}
}   // namespace ns_hkbInternal_hks_CallStack_getCurrentLuaFunction

// @f4 0x141a4f460
namespace ns_hkbInternal_hks_CallStack_getCurrentNumVarArgs {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x12];
    short m12; // +0x12
};


int hkbInternal_hks_CallStack_getCurrentNumVarArgs(Object* apArg1)
{
    return apArg1->m10->m12;
}
}   // namespace ns_hkbInternal_hks_CallStack_getCurrentNumVarArgs

// @f4 0x141a4f470
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentToken {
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
    uint64_t unk58;
};

struct Outer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Inner* inner;
};

void* hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentToken(Outer* self)
{
    return (uint8_t*)self->inner->unk58 + 0x10;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getCurrentToken

// @f4 0x141a4f480
namespace ns_hkbInternal_hks_SimpleCompilerState_getCurrentToken {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkbInternal_hks_CompilerLexer_getCurrentToken(void*);

void hkbInternal_hks_SimpleCompilerState_getCurrentToken(Object* apArg1)
{
    hkbInternal_hks_CompilerLexer_getCurrentToken(apArg1->m10);
}
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_getCurrentToken

// @f4 0x141a4f490
namespace ns_hkbInternal_hks_InternString_getData {
struct Holder {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
};

int* hkbInternal_hks_InternString_getData(Holder* holder) {
    return &holder->unk14;
}
}   // namespace ns_hkbInternal_hks_InternString_getData

// @f4 0x141a4f4a0
namespace ns_hkbInternal_hks_UserData_getData {
// src: PC_PDB_2019 0x141a4f4a0
namespace hkbInternal {
namespace hks {
class UserData {
public:
    void * getData();
};
}
}

void * hkbInternal::hks::UserData::getData()
{
    return reinterpret_cast<void *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x20);
}
}   // namespace ns_hkbInternal_hks_UserData_getData

// @f4 0x141a4f4b0
namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_hkbScriptInternal {
// hkbInternal::hks::HksDynamicVector<BlockState, 16, 2>::getEndIterator
// src: PC_PDB_2019 0x141a4f4b0

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class BlockState {
    public:
        void* m_data[2];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator it(this, m_current, m_top, m_size);
            it.prev();
            return it;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::BlockState ElementType;
typedef HksDynamicVector<ElementType, 16, 2> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_hkbScriptInternal

// @f4 0x141a4f550
namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_hkbScriptInternal_2 {
// hkbInternal::hks::HksDynamicVector<ExpDescription, 4, 2>::getEndIterator
// src: PC_PDB_2019 0x141a4f550

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class ExpDescription {
    public:
        void* m_data[14];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator it(this, m_current, m_top, m_size);
            it.prev();
            return it;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::ExpDescription ElementType;
typedef HksDynamicVector<ElementType, 4, 2> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_hkbScriptInternal_2

// @f4 0x141a4f5f0
namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_hkbScriptInternal_3 {
// hkbInternal::hks::HksDynamicVector<FunctionGenerationState, 4, 4>::getEndIterator
// src: PC_PDB_2019 0x141a4f5f0

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class FunctionGenerationState {
    public:
        void* m_data[0x1e10 / 8];
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator it(this, m_current, m_top, m_size);
            it.prev();
            return it;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::FunctionGenerationState ElementType;
typedef HksDynamicVector<ElementType, 4, 4> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_hkbScriptInternal_3

// @f4 0x141a4f690
namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_hkbScriptInternal_4 {
// hkbInternal::hks::HksDynamicVector<TypeInfo, 4, 2>::getEndIterator
// src: PC_PDB_2019 0x141a4f690

namespace hkbInternal {

struct lua_State;

namespace hks {

class CodeGenerator {
public:
    class FunctionGenerationState {
    public:
        class TypeInfo {
        public:
            void* m_data[3];
        };
    };
};

template <typename T, unsigned int CHUNK_SIZE, unsigned int NUM_SPARE>
class HksDynamicVector {
public:
    struct Chunk {
        T m_data[CHUNK_SIZE];
        T* m_begin;
        Chunk* m_next;
        Chunk* m_prev;
    };

    class iterator {
    public:
        iterator(HksDynamicVector* vector, Chunk* chunk, T* ptr, unsigned int index)
            : m_vector(vector), m_chunk(chunk), m_ptr(ptr), m_index(index)
        {
        }

        T* prev()
        {
            if (m_ptr == 0) {
                return m_ptr;
            }
            if (m_ptr == m_chunk->m_begin) {
                Chunk* prevChunk = m_chunk->m_prev;
                if (prevChunk) {
                    m_chunk = prevChunk;
                    m_ptr = prevChunk->m_begin + (CHUNK_SIZE - 1);
                } else {
                    m_chunk = 0;
                    m_ptr = 0;
                    return 0;
                }
            } else {
                --m_ptr;
            }
            --m_index;
            return m_ptr;
        }

        HksDynamicVector* m_vector;
        Chunk* m_chunk;
        T* m_ptr;
        unsigned int m_index;
    };

    iterator getEndIterator()
    {
        if (m_last) {
            iterator it(this, m_current, m_top, m_size);
            it.prev();
            return it;
        }
        return iterator(this, 0, 0, 0);
    }

    lua_State* m_L;
    Chunk m_inlineChunk;
    Chunk* m_first;
    Chunk* m_current;
    T* m_last;
    T* m_top;
    unsigned int m_size;
    unsigned int m_capacity;
};

typedef CodeGenerator::FunctionGenerationState::TypeInfo ElementType;
typedef HksDynamicVector<ElementType, 4, 2> VectorType;

template VectorType::iterator VectorType::getEndIterator();

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getEndIterator_hkbScriptInternal_4

// @f4 0x141a4f8a0
namespace ns_hkbInternal_hks_CodeGenerator_getLHS {
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(void);

int64_t hkbInternal_hks_CodeGenerator_getLHS(void)
{
  int64_t value1;

  value1 = hkbInternal_hks_CodeGenerator_getTopFun();
  return value1 + 0x1138;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getLHS

// @f4 0x141a4f8c0
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getLastLine {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


int hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getLastLine(Object* apArg1)
{
    return apArg1->m20->m58->m8;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getLastLine

// @f4 0x141a4f8d0
namespace ns_hkbInternal_hks_CompilerLexer_getLastLineNumber {
// src: PC_PDB_2019 0x141a4f8d0  unsigned int hkbInternal::hks::CompilerLexer::getLastLineNumber() const
struct hkbInternal_hks_CompilerLexer_getLastLineNumber
{
    uint8_t pad0[0x5c];   // 0x00
    int value;                // 0x5c
    int get() const;
};

int hkbInternal_hks_CompilerLexer_getLastLineNumber::get() const
{
    return value;
}
}   // namespace ns_hkbInternal_hks_CompilerLexer_getLastLineNumber

// @f4 0x141a4f8e0
namespace ns_hkbInternal_hks_LookaheadReader_getLastReadData {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * hkbInternal_hks_LookaheadReader_getLastReadData();
};

// hkbInternal_hks_LookaheadReader_getLastReadData: returns the pointer stored at offset 0x20 of the object.
void * Object20::hkbInternal_hks_LookaheadReader_getLastReadData()
{
    return this->unk20;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_getLastReadData

// @f4 0x141a4f8f0
namespace ns_hkbInternal_hks_LookaheadReader_getLastReadSize {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t hkbInternal_hks_LookaheadReader_getLastReadSize(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace ns_hkbInternal_hks_LookaheadReader_getLastReadSize

// @f4 0x141a4f900
namespace ns_hkbInternal_hks_InternString_getLength {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {
namespace hks {

class InternString
{
public:
    uint64_t getLength() const;

    unsigned char unknown000[8];
    uint64_t value;
};

uint64_t InternString::getLength() const
{
    return value & 0x3fffffffffffffff;
}

}
}
}   // namespace ns_hkbInternal_hks_InternString_getLength

// @f4 0x141a4f920
namespace ns_hkbInternal_hks_CallStack_getLevel {
int64_t hkbInternal_hks_CallStack_getLevel(int64_t *argument1)
{
  return (argument1[2] - *argument1) / 0x18;
}
}   // namespace ns_hkbInternal_hks_CallStack_getLevel

// @f4 0x141a4f950
namespace ns_hkbInternal_hks_SimpleCompilerState_getLexer {
namespace hkbInternal {

struct lua_State;

namespace hks {

class CompilerLexer;
class InternString;

// Interface base providing the vtable pointer at offset 0.
class CompilerStateInterface
{
public:
    virtual ~CompilerStateInterface();
};

class SimpleCompilerState : public CompilerStateInterface
{
public:
    virtual CompilerLexer* getLexer() const;

private:
    lua_State* m_state;              // +0x08
    CompilerLexer* m_lexer;          // +0x10
    InternString* m_internedSourceName;  // +0x18
};

// Returns the active lexer for this script compilation.
CompilerLexer* SimpleCompilerState::getLexer() const
{
    return m_lexer;
}

}  // namespace hks

}  // namespace hkbInternal

// src: PC_PDB_2019 0x141a4f950
}   // namespace ns_hkbInternal_hks_SimpleCompilerState_getLexer

// @f4 0x141a4f960
namespace ns_hkbInternal_hks_Breakpoint_getLineNumber {
namespace hkbInternal {
namespace hks {

struct lua_State;

class Breakpoint {
public:
    char m_file[512];                       // 0
    char m_expression[512];                 // 512
    Breakpoint* m_next;                     // 1024
    Breakpoint* m_nextInChain;              // 1032
    lua_State* m_coroutine;                 // 1040
    int m_targetHitCount;                   // 1048
    int m_hitCount;                         // 1052
    int m_line;                             // 1056
    int m_refCount;                         // 1060
    int m_bpState;                          // 1064
    int m_hitCountExpression;               // 1068
};

} // namespace hks
} // namespace hkbInternal

// src: PC_PDB_2019 0x141a4f960
int hkbInternal_hks_Breakpoint_getLineNumber(const hkbInternal::hks::Breakpoint* pThis)
{
    return pThis->m_line;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_getLineNumber

// @f4 0x141a4f970
namespace ns_hkbInternal_hks_CodeGenerator_getLoopStack {
extern uint64_t hkbInternal_hks_CodeGenerator_getTopFun(void);

int64_t hkbInternal_hks_CodeGenerator_getLoopStack(void)
{
  int64_t value1;

  value1 = hkbInternal_hks_CodeGenerator_getTopFun();
  return value1 + 0x1708;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_getLoopStack

// @f4 0x141a4fa40
namespace ns_hkbInternal_hks_getNextInstruction {
namespace hkbInternal {
struct lua_State;
struct hksInstruction { uint32_t code; };
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
namespace hks {
struct Method {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    unsigned m_numInstructions;    // 18
    hksInstruction* m_instructions;   // 20
};
hksInstruction* getNextInstruction(lua_State* s, const Method* method, hksInstruction* ip, int& status, size_t offset);
}}

using namespace hkbInternal;

// src: PC_PDB_2019 0x141a4fa40
hksInstruction* hks::getNextInstruction(lua_State* s, const Method* method, hksInstruction* ip, int& status, size_t offset) {
    hksInstruction* next = ip + offset;
    if (next < method->m_instructions + method->m_numInstructions)
        return next;
    hksi_lua_pushlstring(s, "Malformed bytecode stream", 25);
    status = 0;
    return 0;
}
}   // namespace ns_hkbInternal_hks_getNextInstruction

// @f4 0x141a4fb90
namespace ns_hkbInternal_hks_StructInst_getPosOffset {
// addr: 0x141a4fb90

namespace hkbInternal
{
    typedef uint8_t hkUint8;

    union HksValue
    {
        void*  ptr;
        double number;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue     v;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_next;
            uint64_t m_flags;
        };

        struct StructInst : public ChunkHeader
        {
            HksObject getPosOffset(unsigned int offset) const;

            HksValue m_slotStorage[1];
        };

        inline HksObject makeObject(unsigned int t, HksValue v)
        {
            HksObject o;
            o.t = t;
            o.v = v;
            return o;
        }

        // The slots are stored in groups of eight with the group's type bytes in its first slot.
        // src: reasoned from the slot layout (PC_PDB_2019 0x141a4fb90)
        HksObject StructInst::getPosOffset(unsigned int offset) const
        {
            return makeObject(reinterpret_cast<const hkUint8*>(&m_slotStorage[offset & ~size_t(7)])[offset & 7] & 0xF, m_slotStorage[offset]);
        }
    }
}
}   // namespace ns_hkbInternal_hks_StructInst_getPosOffset

// @f4 0x141a4fe50
namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getSourceName {
void hkbInternal_hks_SimpleCompilerState_getSourceName();

void hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getSourceName(void)
{
    hkbInternal_hks_SimpleCompilerState_getSourceName();
    return;
}
}   // namespace ns_hkbInternal_hks_Preprocessor_PreprocessorStateProxy_getSourceName

// @f4 0x141a4fe60
namespace ns_hkbInternal_hks_Debugger_getStackLevelLineNum {
int64_t hkbInternal_hks_Debugger_getStackLevelLineNum(int64_t argument1,uint32_t argument2)
{
  argument2 = argument2 & 0x8000003f;
  if ((int)argument2 < 0) {
    argument2 = (argument2 - 1 | 0xffffffc0) + 1;
  }
  return argument1 + ((int64_t)(int)argument2 + 8) * 4;
}
}   // namespace ns_hkbInternal_hks_Debugger_getStackLevelLineNum

// @f4 0x141a4fe80
namespace ns_hkbInternal_hks_ChunkList_getStart {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkbInternal_hks_ChunkList_getStart();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkbInternal_hks_ChunkList_getStart()
{
    return form;
}
}   // namespace ns_hkbInternal_hks_ChunkList_getStart

// @f4 0x141a4fe90
namespace ns_hkbInternal_hks_StructInst_getStart {
// src: PC_PDB_2019 0x141a4fe90
namespace hkbInternal {
namespace hks {
class StructInst {
private:
    unsigned char * getStart() const;
};
}
}

unsigned char * hkbInternal::hks::StructInst::getStart() const
{
    return reinterpret_cast<unsigned char *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10);
}
}   // namespace ns_hkbInternal_hks_StructInst_getStart

// @f4 0x141a4fea0
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal {
// addr: 0x141a4fea0
// src: hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal game code layout

struct Middle
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* leaf;
};

struct Source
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
    Middle* middle;
    void* unk68;
    void* target;
};

struct Result
{
    Source* source;
    Middle* middle;
    void* leaf;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal(Source* source, Result* result)
{
    if (source->target != 0)
    {
        result->source = source;
        Middle* middle = source->middle;
        result->middle = middle;
        result->leaf = middle->leaf;
        result->unk18 = 0;
        return result;
    }

    result->source = source;
    result->middle = 0;
    result->leaf = 0;
    result->unk18 = 0;
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal

// @f4 0x141a4fee0
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_2 {
struct Node
{
    uint8_t unk00[0x600];
    Node* unk600;
    uint8_t unk608[0x18];
    Node* unk620;
    uint8_t unk628[8];
    void* unk630;
};

struct Result
{
    Node* unk00;
    Node* unk08;
    Node* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_2(Node* __restrict node, Result* result)
{
    result->unk00 = node;

    if (node->unk630 != 0)
    {
        Node* parent = node->unk620;
        result->unk08 = parent;
        result->unk10 = parent->unk600;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_2

// @f4 0x141a4ff20
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_3 {
struct Inner
{
    uint8_t unk00[0x100];
    void* unk100;
};

struct Owner
{
    uint8_t unk00[0x120];
    Inner* unk120;
    uint8_t unk128[8];
    void* unk130;
};

struct Result
{
    Owner* owner;
    Inner* inner;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_3(Owner* owner, Result* result)
{
    if (owner->unk130 != 0)
    {
        result->owner = owner;
        Inner* inner = owner->unk120;
        result->inner = inner;
        result->unk10 = inner->unk100;
        result->unk18 = 0;
    }
    else
    {
        result->owner = owner;
        result->inner = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_3

// @f4 0x141a4ff60
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_4 {
// addr: 0x141a4fea0
// src: hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_4 game code layout

struct Middle
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* leaf;
};

struct Source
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
    Middle* middle;
    void* unk68;
    void* target;
};

struct Result
{
    Source* source;
    Middle* middle;
    void* leaf;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_4(Source* source, Result* result)
{
    if (source->target != 0)
    {
        result->source = source;
        Middle* middle = source->middle;
        result->middle = middle;
        result->leaf = middle->leaf;
        result->unk18 = 0;
        return result;
    }

    result->source = source;
    result->middle = 0;
    result->leaf = 0;
    result->unk18 = 0;
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_4

// @f4 0x141a4ffa0
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_5 {
struct Node
{
    uint8_t unk00[0x1960];
    Node* unk1960;
    uint8_t unk1968[0x18];
    Node* unk1980;
    uint8_t unk1988[8];
    void* unk1990;
};

struct Result
{
    Node* unk00;
    Node* unk08;
    Node* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_5(Node* node, Result* __restrict result)
{
    result->unk00 = node;

    if (node->unk1990 != 0)
    {
        Node* parent = node->unk1980;
        result->unk08 = parent;
        result->unk10 = parent->unk1960;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_5

// @f4 0x141a4ffe0
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_6 {
struct Inner
{
    uint8_t unk00[0x100];
    void* unk100;
};

struct Owner
{
    uint8_t unk00[0x120];
    Inner* unk120;
    uint8_t unk128[8];
    void* unk130;
};

struct Result
{
    Owner* owner;
    Inner* inner;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_6(Owner* owner, Result* result)
{
    if (owner->unk130 != 0)
    {
        result->owner = owner;
        Inner* inner = owner->unk120;
        result->inner = inner;
        result->unk10 = inner->unk100;
        result->unk18 = 0;
    }
    else
    {
        result->owner = owner;
        result->inner = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_6

// @f4 0x141a50020
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_7 {
struct Node
{
    uint8_t unk00[0x440];
    Node* unk440;
    uint8_t unk448[0x18];
    Node* unk460;
    uint8_t unk468[8];
    void* unk470;
};

struct Result
{
    Node* unk00;
    Node* unk08;
    Node* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_7(Node* __restrict node, Result* result)
{
    result->unk00 = node;
    if (node->unk470 != 0)
    {
        Node* parent = node->unk460;
        result->unk08 = parent;
        result->unk10 = parent->unk440;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_7

// @f4 0x141a50060
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_8 {
struct Node
{
    uint8_t unk00[0x1c0];
    void* unk1c0;
    uint8_t unk1c8[0x18];
    Node* unk1e0;
    uint8_t unk1e8[8];
    void* unk1f0;
};

struct Result
{
    Node* unk00;
    Node* unk08;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_8(Node* node, Result* result)
{
    if (node->unk1f0 != 0)
    {
        result->unk00 = node;
        Node* parent = node->unk1e0;
        result->unk08 = parent;
        result->unk10 = parent->unk1c0;
        result->unk18 = 0;
    }
    else
    {
        result->unk00 = node;
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_8

// @f4 0x141a500a0
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_9 {
struct Owner
{
    uint8_t unk00[0x380];
    void* unk380;
    uint8_t unk388[0x18];
    void* unk3a0;
    uint8_t unk3a8[8];
    void* unk3b0;
};

struct Result
{
    Owner* owner;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_9(Owner* owner, Result* result)
{
    if (owner->unk3b0 != 0)
    {
        result->owner = owner;
        void* a = owner->unk3a0;
        result->unk08 = a;
        result->unk10 = *(void**)((uint8_t*)a + 0x380);
        result->unk18 = 0;
    }
    else
    {
        result->owner = owner;
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_9

// @f4 0x141a500e0
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_10 {
struct Node
{
    uint8_t unk00[0x560];
    void* unk560;
    uint8_t unk568[0x18];
    Node* unk580;
    uint8_t unk588[8];
    void* unk590;
};

struct Result
{
    Node* unk00;
    Node* unk08;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_10(Node* __restrict node, Result* result)
{
    result->unk00 = node;
    if (node->unk590 != 0)
    {
        Node* parent = node->unk580;
        result->unk08 = parent;
        result->unk10 = parent->unk560;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_10

// @f4 0x141a50120
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_11 {
struct Node
{
    uint8_t unk00[0x7840];
    Node* unk7840;
    uint8_t unk7848[0x18];
    Node* unk7860;
    uint8_t unk7868[8];
    Node* unk7870;
};

struct Object
{
    Node* unk00;
    Node* unk08;
    Node* unk10;
    uint32_t unk18;
};

Object* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_11(Node* __restrict node, Object* result)
{
    result->unk00 = node;
    if (node->unk7870 != 0)
    {
        Node* parent = node->unk7860;
        result->unk08 = parent;
        result->unk10 = parent->unk7840;
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_11

// @f4 0x141a50160
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_12 {
struct Nested
{
    uint8_t unknown000[0x60];
    void* unknown060;
};

struct Source;

struct Result
{
    Source* source;
    Nested* unknown008;
    void* unknown010;
    uint32_t unknown018;
};

struct Source
{
    uint8_t unknown000[0x80];
    Nested* unknown080;
    uint8_t unknown088[8];
    void* unknown090;
    Result hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_12();
};

Result Source::hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_12()
{
    Result result;
    result.source = this;
    if (unknown090 != 0)
    {
        result.unknown008 = unknown080;
        result.unknown010 = result.unknown008->unknown060;
        result.unknown018 = 0;
    }
    else
    {
        result.unknown008 = 0;
        result.unknown010 = 0;
        result.unknown018 = 0;
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_12

// @f4 0x141a501a0
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_13 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        class CodeGenerator
        {
        public:
            class FunctionGenerationState
            {
            public:
                class TypeInfo
                {
                public:
                    uint32_t unk00;
                    uint32_t unk04;
                };
            };
        };

        template <class T, int N, int G>
        class HksDynamicVector
        {
        public:
            class Node
            {
            public:
                uint8_t storage[0x60];
                T* m_data;
                Node* m_next;
                uint32_t m_count;
                uint32_t m_capacity;
            };

            class iterator
            {
            public:
                iterator(HksDynamicVector* container, Node* node, T* pos, uint32_t index)
                    : m_container(container), m_iterNode(node), m_iterPos(pos), m_index(index)
                {
                }

                HksDynamicVector* m_container;
                Node* m_iterNode;
                T* m_iterPos;
                uint32_t m_index;
            };

            iterator getStartIterator();

            lua_State* m_state;
            Node m_stackNode;
            Node* m_firstNode;
            Node* m_currentNode;
            T* m_bufferCurrentPlace;
            T* m_bufferNextPlace;
            uint32_t m_size;
            uint32_t m_storageSize;
        };

        // src: PC_PDB_2019 0x141a501a0
        template <>
        HksDynamicVector<CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::iterator
        HksDynamicVector<CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::getStartIterator()
        {
            if (m_bufferCurrentPlace != 0)
                return iterator(this, m_firstNode, m_firstNode->m_data, 0);
            return iterator(this, 0, 0, 0);
        }
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_13

// @f4 0x141a501e0
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_14 {
struct Owner
{
    uint8_t unk00[0x180];
    void* unk180;
    uint8_t unk188[0x18];
    void* unk1a0;
    uint8_t unk1a8[8];
    void* unk1b0;
};

struct Result
{
    Owner* owner;
    void* unk08;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_13(Owner* __restrict owner, Result* result)
{
    result->owner = owner;

    if (owner->unk1b0 != 0)
    {
        void* inner = owner->unk1a0;
        result->unk08 = inner;
        result->unk10 = *(void**)((uint8_t*)inner + 0x180);
        result->unk18 = 0;
    }
    else
    {
        result->unk08 = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_14

// @f4 0x141a50220
namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_15 {
struct Node
{
    uint8_t unk00[0x80];
    void* unk80;
};

struct Owner
{
    uint8_t unk00[0xa0];
    Node* unkA0;
    uint8_t unkA8[8];
    void* unkB0;
};

struct Result
{
    Owner* owner;
    Node* node;
    void* unk10;
    uint32_t unk18;
};

Result* hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_14(Owner* __restrict owner, Result* result)
{
    result->owner = owner;

    if (owner->unkB0 != 0)
    {
        Node* node = owner->unkA0;
        result->node = node;
        result->unk10 = node->unk80;
        result->unk18 = 0;
    }
    else
    {
        result->node = 0;
        result->unk10 = 0;
        result->unk18 = 0;
    }

    return result;
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_getStartIterator_hkbScriptInternal_15

// @f4 0x141a50260
namespace ns_hkbInternal_hks_ChunkList_getStartPrev {
// src: PC_PDB_2019 0x141a50260  hkbInternal::hks::ChunkHeader* hkbInternal::hks::ChunkList::getStartPrev()
struct hkbInternal_hks_ChunkList_getStartPrev
{
    hkbInternal_hks_ChunkList_getStartPrev();
};

hkbInternal_hks_ChunkList_getStartPrev::hkbInternal_hks_ChunkList_getStartPrev()
{
}
}   // namespace ns_hkbInternal_hks_ChunkList_getStartPrev

// @f4 0x141a50270
namespace ns_hkbInternal_hks_CompilerToken_getStr {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkbInternal_hks_CompilerToken_getStr();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkbInternal_hks_CompilerToken_getStr()
{
    return form;
}
}   // namespace ns_hkbInternal_hks_CompilerToken_getStr

// @f4 0x141a50280
namespace ns_hkbInternal_hks_StaticStringCache_getStringObject {
uint64_t hkbInternal_hks_StaticStringCache_getStringObject(uint64_t base, int32_t index)
{
    return (uint64_t)(int64_t)index * 16 + base;
}
}   // namespace ns_hkbInternal_hks_StaticStringCache_getStringObject

// @f4 0x141a50290
namespace ns_hkbInternal_HksCompilerSettings_getStrip {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *hkbInternal_HksCompilerSettings_getStrip();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::hkbInternal_HksCompilerSettings_getStrip()
{
    return form;
}
}   // namespace ns_hkbInternal_HksCompilerSettings_getStrip

// @f4 0x141a502a0
namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_getStructIndex {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};


Object2* hkbInternal_hks_CodeGenerator_ExpDescription_getStructIndex(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    apArg2->m8 = apArg1->m20;
    return apArg2;
}
}   // namespace ns_hkbInternal_hks_CodeGenerator_ExpDescription_getStructIndex

// @f4 0x141a502c0
namespace ns_hkbInternal_hks_getTableWeakness {
namespace hkbInternal {

struct lua_State {
    uint8_t reserved[0x68];
};

struct HksObject {
    union {
        __m128 m_bits;
        struct {
            uint32_t m_type;
            uint32_t m_pad;
            uint64_t m_value;
        } m_fields;
    };
};

struct HksString {
    uint64_t reserved0;
    uint64_t m_size;
    uint32_t reserved16;
    char m_data[1];
};

namespace hks {

struct Metatable {};

enum Metamethod : int {
    METAMETHOD_MODE = 0
};

struct HashTable {
    uint8_t reserved[0x10];
    Metatable* m_meta;
};

HksObject HKS_METATABLE_GET(lua_State const*, Metatable*, Metamethod);

static inline uint32_t objectType(HksObject o) {
    return static_cast<uint32_t>(_mm_cvtsi128_si32(_mm_castps_si128(
        _mm_loadu_ps(reinterpret_cast<const float*>(&o.m_bits)))));
}

static inline uint64_t objectValue(HksObject o) {
    return o.m_fields.m_value;
}

static inline __m128i objectBits(const HksObject& o) {
    return _mm_castps_si128(_mm_loadu_ps(reinterpret_cast<const float*>(&o.m_bits)));
}

} // namespace hks
} // namespace hkbInternal

int hkbInternal_hks_getTableWeakness(hkbInternal::lua_State* s, hkbInternal::hks::HashTable const* table)
{
    int result = 0;
    hkbInternal::hks::Metatable* meta = table->m_meta;
    if (meta) {
        const hkbInternal::HksObject value =
            hkbInternal::hks::HKS_METATABLE_GET(s, meta, hkbInternal::hks::METAMETHOD_MODE);
        if ((hkbInternal::hks::objectType(value) & 0xf) == 4) {
            const __m128i valueWord = hkbInternal::hks::objectBits(value);
            const uint64_t bits = static_cast<uint64_t>(
                _mm_cvtsi128_si64(_mm_srli_si128(valueWord, 8)));
            const hkbInternal::HksString* str = reinterpret_cast<const hkbInternal::HksString*>(bits);
            const uint64_t length = str->m_size & 0x3fffffffffffffffULL;
            const char* p = str->m_data;
            if (length > 0) {
                uint64_t count = length;
                do {
                    const char c = *p;
                    if (c == 'k') result |= 2;
                    else if (c == 'v') result |= 1;
                    ++p;
                } while (--count != 0);
            }
        }
    }
    return result;
}
}   // namespace ns_hkbInternal_hks_getTableWeakness

// @f4 0x141a50470
namespace ns_hkbInternal_hks_StructInst_getValue {
namespace hkbInternal {

union HksValue {
    void* ptr;
    unsigned __int64 ui64;
    unsigned char bytes[8];
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

namespace hks {

class InternString;

struct ChunkHeader {
    char pad0[16];
};

class HashTable : public ChunkHeader {
public:
    HksObject getValue(const HksObject* key) const;
};

struct StructSlot {
    InternString* m_name;
    unsigned short m_protoIndex;
    unsigned char m_type;
    unsigned char pad0b[5];
    unsigned char m_slotIndex;
    unsigned char m_position;
    unsigned char pad12[6];
};

struct StructProto {
    unsigned __int64 m_numSlots;
    unsigned __int64 m_unknown08;
    unsigned int m_unknown10;
    unsigned short m_unknown14;
    InternString* m_name;
    StructSlot m_slots[1];

    const StructSlot* findSlot(InternString* name) const {
        for (unsigned __int64 i = 0; i < m_numSlots; ++i) {
            if (m_slots[i].m_name == name) {
                return &m_slots[i];
            }
        }
        return 0;
    }
};

class StructInst : public ChunkHeader {
public:
    HksValue m_slotStorage[2];

    const StructProto* getProto() const {
        return (const StructProto*)m_slotStorage[1].ptr;
    }

    const HashTable* getBacking() const {
        return (const HashTable*)m_slotStorage[3].ptr;
    }

    static HksObject makeObj(unsigned int t, HksValue v) {
        HksObject o;
        o.t = t;
        o.v = v;
        return o;
    }

    HksObject getPosOffset(unsigned char pos) const {
        return makeObj(m_slotStorage[(int)(pos & ~7)].bytes[pos & 7] & 0xf, m_slotStorage[pos]);
    }

    HksObject getAsRegister(const StructSlot* slot) const {
        return getPosOffset(slot->m_position);
    }

    HksObject getValue(const HksObject* key) const;
};

} // namespace hks
} // namespace hkbInternal

extern "C" hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a50470
HksObject StructInst::getValue(const HksObject* key) const
{
    if ((key->t & 0xf) == 4) {
        const StructSlot* slot = getProto()->findSlot((InternString*)key->v.ptr);
        if (slot) {
            return getAsRegister(slot);
        }
    }
    const HashTable* backing = getBacking();
    if (backing) {
        return backing->getValue(key);
    }
    return hkbInternal_hks_NilValue;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_StructInst_getValue

// @f4 0x141a50710
namespace ns_hkbInternal_hks_getmetatable {
namespace hkbInternal {

namespace hks {
struct Metatable;
struct HashTable;
struct UserData;
struct StructInstance;
struct HksGlobal;

struct ChunkHeader {
    void* m_next;
    unsigned __int64 m_flags;
};
}

union HksValue {
    hks::HashTable* table;
    hks::UserData* userData;
    hks::StructInstance* structInst;
    hks::Metatable* metatable;
    uintptr_t raw;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

struct Metatable {
};

struct HashTable {
    void* m_next;
    unsigned __int64 m_flags;
    Metatable* m_metatable;

    HksObject getByString(HksObject key) const;
};

struct UserData {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    Metatable* m_metatable;
};

struct StructInstance {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    void* m_prototype;
    Metatable* m_metatable;
};

struct StaticStringCache {
    HksObject m_objects[43];

    HksObject getTypeName(int type) const
    {
        return m_objects[static_cast<__int64>(type) + 27];
    }
};

struct HksMemoryManager {
    void* m_allocator;
    void* m_allocatorUserData;
    unsigned __int64 m_chunkHeaderSize;
    unsigned __int64 m_allocatedBytes;
    unsigned __int64 m_peakBytes;
    unsigned __int64 m_thresholdBytes;
    void* m_freeListHead;
    void* m_freeListTail;
    void* m_chunkListHead;
    void* m_chunkListTail;
    void* m_pageListHead;
    void* m_pageListTail;
    unsigned __int64 m_pageCount;
    unsigned __int64 m_chunkCount;
    unsigned __int64 m_heapLimit;
    unsigned __int64 m_gcStepMultiplier;
    void* m_allocCallback;
    void* m_freeCallback;
    void* m_errorCallback;
    void* m_panicCallback;
};

struct HksGarbageCollector {
    void* m_grayList;
    void* m_grayAgainList;
    void* m_weakList;
    void* m_allObjects;
    void* m_sweepPos;
    void* m_finalizerList;
    unsigned __int64 m_state;
    unsigned __int64 m_pause;
    unsigned __int64 m_stepSize;
    unsigned __int64 m_debt;
    unsigned __int64 m_estimate;
    unsigned __int64 m_totalBytes;
    unsigned __int64 m_markedBytes;
    unsigned __int64 m_threshold;
    void* m_gcCallback;
    void* m_gcUserData;
    void* m_ephemeronList;
    void* m_toBeClosedList;
    void* m_fixedObjects;
    void* m_oldObjects;
    void* m_survivalList;
    void* m_rootList;
    void* m_tempList;
    void* m_markStack;
};

struct HksStringTable {
    void* m_buckets;
    unsigned __int64 m_bucketCount;
    unsigned __int64 m_entryCount;
    unsigned __int64 m_mask;
    void* m_poolHead;
    void* m_poolTail;
    unsigned __int64 m_poolSize;
    unsigned __int64 m_seed;
    void* m_internHead;
    void* m_internTail;
    unsigned __int64 m_internCount;
    unsigned __int64 m_reserved0;
    void* m_pinnedStrings;
};

struct HksGlobal {
    HksMemoryManager m_memory;
    HksGarbageCollector m_gc;
    HksStringTable m_stringTable;
    void* m_rootState;
    HashTable* m_typeMetatables;
    HksObject m_registry;
    HksObject m_globals;
    HksObject m_defaultEnv;
    StaticStringCache m_staticStrings;
};

static inline int getType(HksObject obj)
{
    return static_cast<int>(obj.t & 0xF);
}

static inline HashTable* getTable(HksObject obj)
{
    return obj.v.table;
}

static inline UserData* getUserData(HksObject obj)
{
    return obj.v.userData;
}

static inline StructInstance* getStruct(HksObject obj)
{
    return obj.v.structInst;
}

// src: PC_PDB_2019 0x141a50710
Metatable* getmetatable(lua_State* s, HksObject const* object)
{
    int type = getType(*object);
    switch (type)
    {
    case 5:
        return getTable(*object)->m_metatable;
    case 7:
        return getUserData(*object)->m_metatable;
    case 12:
        return getStruct(*object)->m_metatable;
    default:
    {
        HksObject mt;
        mt = s->m_global->m_typeMetatables->getByString(
            s->m_global->m_staticStrings.getTypeName(type));
        int mtType = static_cast<int>(mt.t & 0xF);
        if (mtType == 0)
            return 0;
        if (mtType == 12)
            return reinterpret_cast<Metatable*>(mt.v.raw | 1);
        return mt.v.metatable;
    }
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_getmetatable

// @f4 0x141a507d0
namespace ns_hkbInternal_hks_getmetatable_register {
namespace hkbInternal {

namespace hks {
struct Metatable;
struct HashTable;
struct UserData;
struct StructInstance;
struct HksGlobal;

struct ChunkHeader {
    void* m_next;
    unsigned __int64 m_flags;
};
}

union HksValue {
    hks::HashTable* table;
    hks::UserData* userData;
    hks::StructInstance* structInst;
    hks::Metatable* metatable;
    uintptr_t raw;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

struct lua_State : hks::ChunkHeader {
    hks::HksGlobal* m_global;
};

namespace hks {

struct Metatable {
};

struct HashTable {
    void* m_next;
    unsigned __int64 m_flags;
    Metatable* m_metatable;

    HksObject getByString(HksObject key) const;
};

struct UserData {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    Metatable* m_metatable;
};

struct StructInstance {
    void* m_next;
    unsigned __int64 m_flags;
    void* m_env;
    void* m_prototype;
    Metatable* m_metatable;
};

struct StaticStringCache {
    HksObject m_objects[43];

    HksObject getTypeName(int type) const
    {
        return m_objects[static_cast<__int64>(type) + 27];
    }
};

struct HksMemoryManager {
    void* m_allocator;
    void* m_allocatorUserData;
    unsigned __int64 m_chunkHeaderSize;
    unsigned __int64 m_allocatedBytes;
    unsigned __int64 m_peakBytes;
    unsigned __int64 m_thresholdBytes;
    void* m_freeListHead;
    void* m_freeListTail;
    void* m_chunkListHead;
    void* m_chunkListTail;
    void* m_pageListHead;
    void* m_pageListTail;
    unsigned __int64 m_pageCount;
    unsigned __int64 m_chunkCount;
    unsigned __int64 m_heapLimit;
    unsigned __int64 m_gcStepMultiplier;
    void* m_allocCallback;
    void* m_freeCallback;
    void* m_errorCallback;
    void* m_panicCallback;
};

struct HksGarbageCollector {
    void* m_grayList;
    void* m_grayAgainList;
    void* m_weakList;
    void* m_allObjects;
    void* m_sweepPos;
    void* m_finalizerList;
    unsigned __int64 m_state;
    unsigned __int64 m_pause;
    unsigned __int64 m_stepSize;
    unsigned __int64 m_debt;
    unsigned __int64 m_estimate;
    unsigned __int64 m_totalBytes;
    unsigned __int64 m_markedBytes;
    unsigned __int64 m_threshold;
    void* m_gcCallback;
    void* m_gcUserData;
    void* m_ephemeronList;
    void* m_toBeClosedList;
    void* m_fixedObjects;
    void* m_oldObjects;
    void* m_survivalList;
    void* m_rootList;
    void* m_tempList;
    void* m_markStack;
};

struct HksStringTable {
    void* m_buckets;
    unsigned __int64 m_bucketCount;
    unsigned __int64 m_entryCount;
    unsigned __int64 m_mask;
    void* m_poolHead;
    void* m_poolTail;
    unsigned __int64 m_poolSize;
    unsigned __int64 m_seed;
    void* m_internHead;
    void* m_internTail;
    unsigned __int64 m_internCount;
    unsigned __int64 m_reserved0;
    void* m_pinnedStrings;
};

struct HksGlobal {
    HksMemoryManager m_memory;
    HksGarbageCollector m_gc;
    HksStringTable m_stringTable;
    void* m_rootState;
    HashTable* m_typeMetatables;
    HksObject m_registry;
    HksObject m_globals;
    HksObject m_defaultEnv;
    StaticStringCache m_staticStrings;
};

static inline int getType(HksObject obj)
{
    return static_cast<int>(obj.t & 0xF);
}

static inline HashTable* getTable(HksObject obj)
{
    return obj.v.table;
}

static inline UserData* getUserData(HksObject obj)
{
    return obj.v.userData;
}

static inline StructInstance* getStruct(HksObject obj)
{
    return obj.v.structInst;
}

// src: PC_PDB_2019 0x141a507d0
Metatable* getmetatable_register(lua_State* s, HksObject object)
{
    int type = getType(object);
    switch (type)
    {
    case 5:
        return getTable(object)->m_metatable;
    case 7:
        return getUserData(object)->m_metatable;
    case 12:
        return getStruct(object)->m_metatable;
    default:
    {
        HksObject mt;
        mt = s->m_global->m_typeMetatables->getByString(
            s->m_global->m_staticStrings.getTypeName(type));
        int mtType = static_cast<int>(mt.t & 0xF);
        if (mtType == 0)
            return 0;
        if (mtType == 12)
            return reinterpret_cast<Metatable*>(mt.v.raw | 1);
        return mt.v.metatable;
    }
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_getmetatable_register

// @f4 0x141a50890
namespace ns_hkbInternal_hks_gettable_event {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
struct UserData;
struct Metatable;
}

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        hks::HashTable* table;
        hks::StructInst* structInst;
        hks::UserData* userData;
        hks::Metatable* metatable;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_INDEX = 1
};

struct HashTable {
    uint8_t unk00[0x10];
    Metatable* metatable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByNumber(float key) const;
    HksObject getByString(HksObject key) const;
};

struct UserData {
    uint8_t unk00[0x18];
    Metatable* metatable;
};

struct StructInst {
    uint8_t unk00[0x20];
    Metatable* metatable;
    HashTable* extraTable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByString(HksObject key) const;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
HksObject gettable_event_outofline_table(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_struct(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_other(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_tail(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject t, float k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

}  // namespace hks

struct GlobalState {
    uint8_t unk00[0x1d0];
    hks::HashTable* typeMetatables;
    uint8_t unk1d8[0x1e0];
    HksObject typeNames[16];
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
};

}  // namespace hkbInternal

static __forceinline uint32_t getType(hkbInternal::HksObject o) { return o.t & 0xfU; }
static __forceinline hkbInternal::hks::HashTable* asTable(hkbInternal::HksObject o) { return o.v.table; }
static __forceinline hkbInternal::hks::StructInst* asStruct(hkbInternal::HksObject o) { return o.v.structInst; }
static __forceinline hkbInternal::hks::UserData* asUserData(hkbInternal::HksObject o) { return o.v.userData; }

// src: PC_PDB_2019 0x141a50890
hkbInternal::HksObject gettable_event(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject t,
    const hkbInternal::HksObject* k,
    const hkbInternal::hksInstruction* pc,
    uint32_t meta) {
    if (getType(t) == 5U) {
        {
            hkbInternal::HksObject res = asTable(t)->getValue(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_outofline_table(s, t, k, pc, meta);
    }
    if (getType(t) == 12U) {
        {
            hkbInternal::HksObject res = asStruct(t)->getValue(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_outofline_struct(s, t, k, pc, meta);
    }
    return hkbInternal::hks::gettable_event_outofline_other(s, t, k, pc, meta);
}
}   // namespace ns_hkbInternal_hks_gettable_event

// @f4 0x141a509d0
namespace ns_hkbInternal_hks_gettable_event_number {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
}

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        hks::HashTable* table;
        hks::StructInst* structInst;
        uint64_t raw;
    } v;
};

}  // namespace hkbInternal

extern "C" extern hkbInternal::HksObject hkbInternal_hks_NilValue;

namespace hkbInternal {
namespace hks {

struct HashTable {
    HksObject getByNumber(float key) const;
};

struct StructInst {
    uint8_t unk00[0x28];
    HashTable* extraTable;

    __forceinline HksObject getByNumber(float key) const {
        if (extraTable) {
            return extraTable->getByNumber(key);
        }
        return hkbInternal_hks_NilValue;
    }
};

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);

}  // namespace hks
}  // namespace hkbInternal

static __forceinline uint32_t getType(hkbInternal::HksObject o) { return o.t & 0xfU; }
static __forceinline hkbInternal::hks::HashTable* asTable(hkbInternal::HksObject o) { return o.v.table; }
static __forceinline hkbInternal::hks::StructInst* asStruct(hkbInternal::HksObject o) { return o.v.structInst; }

// src: PC_PDB_2019 0x141a509d0
hkbInternal::HksObject gettable_event_number(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject t,
    float k,
    const hkbInternal::hksInstruction* pc,
    uint32_t meta) {
    if (getType(t) == 5U) {
        {
            hkbInternal::HksObject res = asTable(t)->getByNumber(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_number_outofline_table(s, t, k, pc, meta);
    }
    if (getType(t) == 12U) {
        {
            hkbInternal::HksObject res = asStruct(t)->getByNumber(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_number_outofline_struct(s, t, k, pc, meta);
    }
    return hkbInternal::hks::gettable_event_number_outofline_other(s, t, k, pc, meta);
}
}   // namespace ns_hkbInternal_hks_gettable_event_number

// @f4 0x141a50b40
namespace ns_hkbInternal_hks_gettable_event_string {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

namespace hks {
struct HashTable;
struct StructInst;
struct UserData;
struct Metatable;
}

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        hks::HashTable* table;
        hks::StructInst* structInst;
        hks::UserData* userData;
        hks::Metatable* metatable;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_INDEX = 1
};

struct HashTable {
    uint8_t unk00[0x10];
    Metatable* metatable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByNumber(float key) const;
    HksObject getByString(HksObject key) const;
};

struct UserData {
    uint8_t unk00[0x18];
    Metatable* metatable;
};

struct StructInst {
    uint8_t unk00[0x20];
    Metatable* metatable;
    HashTable* extraTable;

    HksObject getValue(const HksObject* key) const;
    HksObject getByString(HksObject key) const;
};

HksObject HKS_METATABLE_GET(const lua_State* s, Metatable* mt, Metamethod mm);
HksObject gettable_event_outofline_table(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_struct(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_other(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_outofline_tail(lua_State* s, HksObject t, const HksObject* k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_number_outofline_table(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_struct(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_other(lua_State* s, HksObject t, float k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_number_outofline_tail(lua_State* s, HksObject t, float k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

HksObject gettable_event_string_outofline_table(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_struct(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_other(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, uint32_t meta);
HksObject gettable_event_string_outofline_tail(lua_State* s, HksObject t, HksObject k, const hksInstruction* pc, const HksObject* mm, uint32_t meta);

}  // namespace hks

struct GlobalState {
    uint8_t unk00[0x1d0];
    hks::HashTable* typeMetatables;
    uint8_t unk1d8[0x1e0];
    HksObject typeNames[16];
};

struct lua_State {
    uint8_t unk00[0x10];
    GlobalState* global;
};

}  // namespace hkbInternal

static __forceinline uint32_t getType(hkbInternal::HksObject o) { return o.t & 0xfU; }
static __forceinline hkbInternal::hks::HashTable* asTable(hkbInternal::HksObject o) { return o.v.table; }
static __forceinline hkbInternal::hks::StructInst* asStruct(hkbInternal::HksObject o) { return o.v.structInst; }
static __forceinline hkbInternal::hks::UserData* asUserData(hkbInternal::HksObject o) { return o.v.userData; }

// src: PC_PDB_2019 0x141a50b40
hkbInternal::HksObject gettable_event_string(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject t,
    hkbInternal::HksObject k,
    const hkbInternal::hksInstruction* pc,
    uint32_t meta) {
    if (getType(t) == 5U) {
        {
            hkbInternal::HksObject res = asTable(t)->getByString(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_string_outofline_table(s, t, k, pc, meta);
    }
    if (getType(t) == 12U) {
        {
            hkbInternal::HksObject res = asStruct(t)->getByString(k);
            if ((res.t & 0xfU) != 0U) {
                return res;
            }
        }
        return hkbInternal::hks::gettable_event_string_outofline_struct(s, t, k, pc, meta);
    }
    return hkbInternal::hks::gettable_event_string_outofline_other(s, t, k, pc, meta);
}
}   // namespace ns_hkbInternal_hks_gettable_event_string

// @f4 0x141a50d70
namespace ns_hkbInternal_hks_Breakpoint_hitCountMatch {
namespace hkbInternal { namespace hks {
class Breakpoint {
public:
    enum HitCondition { HIT_LESS = -1, HIT_EQUAL = 0, HIT_GREATER = 1, HIT_ALWAYS = 2 };
    int hitCountMatch();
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
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    int m_hitCountTarget;   // 418
    int m_hitCount;         // 41c
    uint64_t unk420;
    uint32_t unk428;
    int m_hitCondition;     // 42c
};
}}

// src: PC_PDB_2019 0x141a50d70
int hkbInternal::hks::Breakpoint::hitCountMatch() {
    switch (m_hitCondition) {
    case HIT_LESS:
        return m_hitCount < m_hitCountTarget;
    case HIT_EQUAL:
        return m_hitCount == m_hitCountTarget;
    case HIT_GREATER:
        return m_hitCount > m_hitCountTarget;
    case HIT_ALWAYS:
        return 1;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hks_Breakpoint_hitCountMatch

// @f4 0x141a50dd0
namespace ns_hkbInternal_hksAlloc {
extern void (*imp_aligned_malloc)(void);

void hkbInternal_hksAlloc(void)
{
    imp_aligned_malloc();
    return;
}
}   // namespace ns_hkbInternal_hksAlloc

// @f4 0x141a50de0
namespace ns_hkbInternal_hksFree {
extern void (*imp_aligned_free)(void);

void hkbInternal_hksFree(void)
{
    imp_aligned_free();
    return;
}
}   // namespace ns_hkbInternal_hksFree

// @f4 0x141a50df0
namespace ns_hkbInternal_hks_createstruct {
void hkbInternal_hksi_hks_createstruct();

void hkbInternal_hks_createstruct(void)
{
    hkbInternal_hksi_hks_createstruct();
    return;
}
}   // namespace ns_hkbInternal_hks_createstruct

// @f4 0x141a50e00
namespace ns_hkbInternal_hks_getCycles {
uint64_t hkbInternal_hks_getCycles(void)
{
    return __rdtsc();
}
}   // namespace ns_hkbInternal_hks_getCycles

// @f4 0x141a50e10
namespace ns_hkbInternal_hks_getFrequencyInKilohertz {
void hkbInternal_hks_calculateFrequency();

void hkbInternal_hks_getFrequencyInKilohertz(void)
{
    hkbInternal_hks_calculateFrequency();
    return;
}
}   // namespace ns_hkbInternal_hks_getFrequencyInKilohertz

// @f4 0x141a50e20
namespace ns_hkbInternal_hks_hks_htonll {
extern "C" {
typedef unsigned long (*HtonlFn)(unsigned long);
extern HtonlFn imp_htonl;
}

uint64_t hkbInternal_hks_hks_htonll(uint64_t value)
{
    uint64_t result;
    uint32_t low = (uint32_t)value;
    result = value;
    *(uint32_t*)&result = imp_htonl((uint32_t)(value >> 32));
    *(uint32_t*)((uint8_t*)&result + 4) = imp_htonl(low);
    return result;
}
}   // namespace ns_hkbInternal_hks_hks_htonll

// @f4 0x141a50e70
namespace ns_hkbInternal_hks_hks_ntohll {
extern "C" {
typedef unsigned long (*HtonlFn)(unsigned long);
extern HtonlFn imp_ntohl;
}

uint64_t hkbInternal_hks_hks_ntohll(uint64_t value)
{
    uint64_t result;
    uint32_t low = (uint32_t)value;
    result = value;
    *(uint32_t*)&result = imp_ntohl((uint32_t)(value >> 32));
    *(uint32_t*)((uint8_t*)&result + 4) = imp_ntohl(low);
    return result;
}
}   // namespace ns_hkbInternal_hks_hks_ntohll

// @f4 0x141a50eb0
namespace ns_hkbInternal_hks_obj_getstack {
// src: PC_PDB_2019 0x141a50eb0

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

void hks_obj_getstack(lua_State* s, int index, HksObject* out) {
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
            out->t = 0;
            return;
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
    *out = *o;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_obj_getstack

// @f4 0x141a50fa0
namespace ns_hkbInternal_hks_obj_isboolean {
struct Object
{
    uint8_t unknown000;
};

int hkbInternal_hks_obj_isboolean(Object* object)
{
    return (object->unknown000 & 0xf) == 1;
}
}   // namespace ns_hkbInternal_hks_obj_isboolean

// @f4 0x141a50fb0
namespace ns_hkbInternal_hks_obj_iscfunction {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    struct HksObject
    {
        uint8_t unknown000;
    };
}

int hkbInternal_hks_obj_iscfunction(const hkbInternal::HksObject* x)
{
    return (x->unknown000 & 0xf) == 0xa;
}
}   // namespace ns_hkbInternal_hks_obj_iscfunction

// @f4 0x141a50fc0
namespace ns_hkbInternal_hks_obj_isfunction {
uint32_t hkbInternal_hks_obj_isfunction(const uint32_t* object)
{
    uint32_t value = *object & 0xf;
    return value - 9 <= 1;
}
}   // namespace ns_hkbInternal_hks_obj_isfunction

// @f4 0x141a50fe0
namespace ns_hkbInternal_hks_obj_isifunction {
struct Object
{
    uint8_t unknown000;
};

int hkbInternal_hks_obj_isifunction(Object* object)
{
    return (object->unknown000 & 0xf) == 9;
}
}   // namespace ns_hkbInternal_hks_obj_isifunction

// @f4 0x141a50ff0
namespace ns_hkbInternal_hks_obj_isnil {
// src: PC_PDB_2019 0x141a50ff0

namespace hkbInternal
{
    // A Lua value: the type tag and the payload.
    struct HksObject
    {
        unsigned int t;
        uint8_t m_value[12];
    };

    // src: PC_PDB_2019 0x141a50ff0
    int hks_obj_isnil(HksObject const* x)
    {
        return (x->t & 0xf) == 0;
    }
}
}   // namespace ns_hkbInternal_hks_obj_isnil

// @f4 0x141a52020
namespace ns_hkbInternal_hksi_lua_isstring {
namespace hkbInternal
{

struct HksObject
{
    uint32_t t;
    uint32_t pad04;
    void* v;
};

struct CClosure
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* m_env;
    uint64_t unk20;
    uint64_t unk28;
    HksObject m_upvalues[1];
};

namespace hks
{

struct ChunkHeader
{
    uint64_t unk00;
    uint64_t unk08;
};

struct HksGlobal
{
    uint64_t unk00[57];
    HksObject m_registry;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    uint64_t m_callStack[6];
    hks::ApiStack m_apistack;
    void* pending;
    HksObject globals;
    HksObject m_cEnv;
};

int hksi_lua_isstring(lua_State* s, int index);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a52020
int hkbInternal::hksi_lua_isstring(hkbInternal::lua_State* s, int index)
{
    const HksObject* obj;
    if (index > -10000)
    {
        if (index > 0)
        {
            HksObject* candidate = s->m_apistack.base + index - 1;
            if (candidate < s->m_apistack.top)
            {
                obj = candidate;
                goto check_type;
            }
        }
        else if (index < 0)
        {
            HksObject* candidate = s->m_apistack.top + index;
            if (candidate >= s->m_apistack.base)
            {
                obj = candidate;
                goto check_type;
            }
        }
        return 0;
    }
    else if (index == -10000)
    {
        obj = &s->m_global->m_registry;
    }
    else if (index == -10002)
    {
        obj = &s->globals;
    }
    else if (index == -10001)
    {
        CClosure* c = (CClosure*)s->m_apistack.base[-1].v;
        void* env = c->m_env;
        s->m_cEnv.t = 5;
        s->m_cEnv.v = env;
        obj = &s->m_cEnv;
    }
    else
    {
        CClosure* c = (CClosure*)s->m_apistack.base[-1].v;
        obj = &c->m_upvalues[-10003 - index];
    }

check_type:
    if (((obj->t & 0xF) - 3u) <= 1u)
        return 1;
    return 0;
}
}   // namespace ns_hkbInternal_hksi_lua_isstring

// @f4 0x141a52120
namespace ns_hkbInternal_hksi_lua_istable {
// src: PC_PDB_2019 0x141a52120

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

int hksi_lua_istable(lua_State* s, int index) {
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
    int t = o->t & 0xF; return t == 5 || t == 0xC;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_istable

// @f4 0x141a521e0
namespace ns_hkbInternal_hksi_lua_isthread {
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

// Returns non-zero if the Lua stack value at index has Havok Script type tag 8.
// src: PC_PDB_2019 0x141a521e0
int hksi_lua_isthread(lua_State* s, int index) {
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
    return (static_cast<uint8_t>(o->t) & 0xF) == 8;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_isthread

// @f4 0x141a522d0
namespace ns_hkbInternal_hksi_lua_isuserdata {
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

int hkbInternal_hksi_lua_isuserdata(lua_State* s, int index)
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
    uint32_t t = obj->t & 0xf;
    if (t == 7 || t == 2) {
        return 1;
    }
    return 0;
}
}   // namespace ns_hkbInternal_hksi_lua_isuserdata

// @f4 0x141a52390
namespace ns_hkbInternal_hksi_lua_lessthan {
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

int hks_obj_lessthan(lua_State* L, const HksObject* a, const HksObject* b);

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

// src: PC_PDB_2019 0x141a52390
int hksi_lua_cmp(hkbInternal::lua_State* L, int idx1, int idx2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr(L, idx1, inv1);
    const hkbInternal::HksObject* o2 = index2adr(L, idx2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_lessthan(L, o1, o2);
}
}   // namespace ns_hkbInternal_hksi_lua_lessthan

// @f4 0x141a52530
namespace ns_hkbInternal_hksi_lua_next {
// src: PC_PDB_2019 0x141a52530

namespace hkbInternal
{
    struct HksTable;
    struct HksClosure;
    struct HksGlobal;
    struct HksObject;

    enum HksObjectType
    {
        HKS_TNIL = 0,
        HKS_TBOOLEAN = 1,
        HKS_TLIGHTUSERDATA = 2,
        HKS_TNUMBER = 3,
        HKS_TSTRING = 4,
        HKS_TTABLE = 5,
        HKS_TFUNCTION = 6,
        HKS_TUSERDATA = 7,
        HKS_TTHREAD = 8,
        HKS_TPROTO = 9,
        HKS_TUPVAL = 10,
        HKS_TINTEGER = 11
    };

    enum
    {
        HKS_REGISTRYINDEX = -10000,
        HKS_ENVIRONINDEX = -10001,
        HKS_GLOBALSINDEX = -10002,
        HKS_UPVALUEINDEX = -10003
    };

    struct HksObject
    {
        HksObjectType type;
        unsigned int  flags;
        union
        {
            HksTable*   h_table;
            HksClosure* h_closure;
            void*       pointer;
        } value;
    };

    struct HksGlobal
    {
        unsigned char m_reserved_000[0x1C8];
        HksObject     registry;
    };

    struct HksClosure
    {
        unsigned char m_reserved_00[0x18];
        HksTable*     m_env;
        unsigned char m_reserved_20[0x10];
        HksObject     m_upvalues[1];
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* stack;
    };

    struct lua_State
    {
        unsigned char m_reserved_00[0x10];
        HksGlobal*    m_global;
        unsigned char m_reserved_18[0x30];
        ApiStack      m_apistack;
        unsigned char m_reserved_58[0x18];
        HksObject     globals;
        HksObject     m_cEnv;
    };

    void hks_obj_next(lua_State* s, const HksObject* table, HksObject* key, HksObject* value);

    int hksi_lua_next(lua_State* s, int index)
    {
        HksObject* obj;

        if (index > HKS_REGISTRYINDEX)
        {
            if (index > 0)
                obj = s->m_apistack.stack + index - 1;
            else
                obj = &s->m_apistack.top[index];
        }
        else if (index == HKS_REGISTRYINDEX)
        {
            obj = &s->m_global->registry;
        }
        else if (index == HKS_GLOBALSINDEX)
        {
            obj = &s->globals;
        }
        else if (index == HKS_ENVIRONINDEX)
        {
            HksTable* env = s->m_apistack.stack[-1].value.h_closure->m_env;
            s->m_cEnv.type = HKS_TTABLE;
            s->m_cEnv.value.h_table = env;
            obj = &s->m_cEnv;
        }
        else
        {
            int n = HKS_UPVALUEINDEX - index;
            HksClosure* closure = s->m_apistack.stack[-1].value.h_closure;
            obj = &closure->m_upvalues[n];
        }

        HksObject* top = s->m_apistack.top;
        hks_obj_next(s, obj, top - 1, top);
        s->m_apistack.top = top + 1;
        if ((top[-1].type & 0x0F) == 0)
        {
            s->m_apistack.top -= 2;
            return 0;
        }
        return 1;
    }
}
}   // namespace ns_hkbInternal_hksi_lua_next

// @f4 0x141a52620
namespace ns_hkbInternal_hksi_lua_objlen {
// src: PC_PDB_2019 0x141a52620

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

extern "C" size_t hkbInternal_hks_obj_objlen(void* s, void* o);

size_t hksi_lua_objlen(lua_State* s, int index) {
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
    return hkbInternal_hks_obj_objlen(s, o);
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_objlen

// @f4 0x141a526e0
namespace ns_hkbInternal_hksi_lua_pop {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State
    {
        uint8_t unknown000[0x48];
        int64_t unknown048;
    };
}

void hkbInternal_hksi_lua_pop(hkbInternal::lua_State* object, int count)
{
    object->unknown048 += (-(int64_t)count) * 16;
}
}   // namespace ns_hkbInternal_hksi_lua_pop

// @f4 0x141a526f0
namespace ns_hkbInternal_hksi_lua_pushboolean {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


void* hkbInternal_hksi_lua_pushboolean(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m48;
    apArg1->m48->m0 = 1;
    value->m8 = (apArg2 != 0);
    apArg1->m48 = (Object2*)&value->m10;
    return &value->m10;
}
}   // namespace ns_hkbInternal_hksi_lua_pushboolean

// @f4 0x141a52710
namespace ns_hkbInternal_hksi_lua_pushinteger {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal
{
    struct StackValue
    {
        uint32_t type;
        uint8_t unknown004[4];
        float value;
        uint8_t unknown00c[4];
    };

    struct lua_State
    {
        uint8_t unknown000[0x48];
        StackValue* stackTop;
    };
}

void hkbInternal_hksi_lua_pushinteger(hkbInternal::lua_State* s, int n)
{
    hkbInternal::StackValue* value = s->stackTop;
    value->type = 3;
    value->value = static_cast<float>(n);
    s->stackTop = value + 1;
}
}   // namespace ns_hkbInternal_hksi_lua_pushinteger

// @f4 0x141a52730
namespace ns_hkbInternal_hksi_lua_pushlightuserdata {
void hkbInternal_hksi_lua_pushlightuserdata(int64_t argument1,uint64_t argument2)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x48);
  *(uint64_t *)(value1 + 2) = argument2;
  *value1 = 2;
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return;
}
}   // namespace ns_hkbInternal_hksi_lua_pushlightuserdata

// @f4 0x141a52750
namespace ns_hkbInternal_hksi_lua_pushlstring {
namespace hkbInternal {

struct HksObj {
    uint32_t t;
    void* v;
};

struct lua_State {
    uint8_t pad00[0x48];
    HksObj* top;
};

extern "C" {
HksObj __fastcall hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* str, size_t len, uint32_t hash);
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

// Hashes and interns a length-delimited string and pushes it onto the Lua stack.
// src: PC_PDB_2019 0x141a52750
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len) {
    HksObj obj = hkbInternal_hks_obj_newlstringhashed(s, str, len, stringHash_inline(str, len));
    HksObj* top = s->top;
    *top = obj;
    s->top = top + 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_pushlstring

// @f4 0x141a529d0
namespace ns_hkbInternal_hksi_lua_pushlstring_forceinlined {
namespace hkbInternal {

struct HksObj {
    uint32_t t;
    void* v;
};

struct lua_State {
    uint8_t pad00[0x48];
    HksObj* top;
};

extern "C" {
HksObj __fastcall hkbInternal_hks_obj_newlstringhashed(lua_State* s, const char* str, size_t len, uint32_t hash);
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

// Hashes and interns a length-delimited string and pushes it onto the Lua stack.
// src: PC_PDB_2019 0x141a529d0
void lua_pushlstring_forceinlined(lua_State* s, const char* str, size_t len) {
    HksObj obj = hkbInternal_hks_obj_newlstringhashed(s, str, len, stringHash_inline(str, len));
    HksObj* top = s->top;
    *top = obj;
    s->top = top + 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_pushlstring_forceinlined

// @f4 0x141a52cf0
namespace ns_hkbInternal_hksi_lua_pushvalue {
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    union {
        void* ptr;
        uint64_t raw;
    } v;
};

struct CClosure {
    uint8_t pad0[0x18];
    void* m_env;
    uint8_t pad1[0x10];
    HksObject m_upvalues[1];
};

namespace hks {

struct HksGlobal {
    uint8_t pad0[0x1c8];
    HksObject m_registry;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* bottom;
    HksObject* end;
};

} // namespace hks

struct lua_State {
    uint8_t pad0[0x10];
    hks::HksGlobal* m_global;
    uint8_t pad1[0x30];
    hks::ApiStack m_apistack;
    uint8_t pad2[0x08];
    HksObject globals;
    HksObject m_cEnv;
};

// src: PC_PDB_2019 0x141a52cf0
void hksi_lua_pushvalue(lua_State* s, int index) {
    HksObject* obj;
    if (index > -10000) {
        if (index > 0) {
            obj = s->m_apistack.base + index - 1;
        } else {
            obj = s->m_apistack.top + index;
        }
    } else {
        if (index == -10000) {
            obj = &s->m_global->m_registry;
        } else if (index == -10002) {
            obj = &s->globals;
        } else if (index == -10001) {
            CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v.ptr);
            void* env = cl->m_env;
            s->m_cEnv.t = 5;
            s->m_cEnv.v.ptr = env;
            obj = &s->m_cEnv;
        } else {
            CClosure* cl = reinterpret_cast<CClosure*>(s->m_apistack.base[-1].v.ptr);
            obj = &cl->m_upvalues[-10003 - index];
        }
    }

    HksObject* top = s->m_apistack.top;
    *top = *obj;
    s->m_apistack.top = top + 1;
}

} // namespace hkbInternal
}   // namespace ns_hkbInternal_hksi_lua_pushvalue

// @f4 0x141a52da0
namespace ns_hkbInternal_hksi_lua_rawequal {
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

int hks_obj_rawequal(lua_State* L, const HksObject* a, const HksObject* b);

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

// src: PC_PDB_2019 0x141a52da0
int hksi_lua_cmp(hkbInternal::lua_State* L, int idx1, int idx2) {
    int inv1;
    int inv2;
    const hkbInternal::HksObject* o1 = index2adr(L, idx1, inv1);
    const hkbInternal::HksObject* o2 = index2adr(L, idx2, inv2);
    if (inv1 || inv2) {
        return 0;
    }
    return hkbInternal::hks_obj_rawequal(L, o1, o2);
}
}   // namespace ns_hkbInternal_hksi_lua_rawequal

// @f4 0x141a52f40
namespace ns_hkbInternal_hksi_lua_rawget {
struct HksObject
{
    uint32_t value;
    uint32_t type;
    uint64_t data;
};

struct lua_State
{
    uint8_t pad00[0x10];
    void* m_global;
    uint8_t pad18[0x30];
    HksObject* data48;
    HksObject* data50;
    uint8_t pad58[0x18];
    uint32_t special;
    uint8_t pad5c[4];
    uint64_t pad60;
    uint64_t pad68;
    uint64_t pad70;
    uint64_t pad78;
    uint64_t pad80;
    uint64_t pad88;
};

void hkbInternal_hks_obj_rawget(lua_State* s, const HksObject* entry, const HksObject* end, const HksObject* aEnd2);

// src: PC_PDB_2019 0x141a52f40
void hksi_lua_rawget(lua_State* s, int index)
{
    const HksObject* entry;

    if (index > -10000)
    {
        if (index > 0)
            entry = (const HksObject*)((uint8_t*)s->data50 + ((int64_t)index * 16 - 16));
        else
            entry = (const HksObject*)((uint8_t*)s->data48 + ((int64_t)index * 16));
    }
    else if (index == -10000)
        entry = (const HksObject*)((uint8_t*)s->m_global + 0x1c8);
    else if (index == -10002)
        entry = (const HksObject*)((uint8_t*)s + 0x70);
    else if (index == -10001)
    {
        HksObject* source = s->data50;
        void* prior = *(void**)((uint8_t*)source - 8);
        uint64_t value = *(uint64_t*)((uint8_t*)prior + 0x18);
        *(uint32_t*)((uint8_t*)s + 0x80) = 5;
        *(uint64_t*)((uint8_t*)s + 0x88) = value;
        entry = (const HksObject*)((uint8_t*)s + 0x80);
    }
    else
    {
        int adjusted = -10003 - index;
        int64_t offset = (int64_t)adjusted + 3;
        HksObject* base = s->data50;
        void* origin = *(void**)((uint8_t*)base - 8);
        entry = (const HksObject*)((uint8_t*)origin + (offset * 16));
    }

    const HksObject* end = s->data48 - 1;
    const HksObject* top = s->data48 - 1;
    hkbInternal_hks_obj_rawget(s, entry, end, top);
}
}   // namespace ns_hkbInternal_hksi_lua_rawget

// @f4 0x141a540c0
namespace ns_hkbInternal_hksi_lua_type {
namespace hkbInternal {
namespace hks {
typedef struct { int type; void* value; } HksObject;
typedef struct { HksObject* top; HksObject* base; } ApiStack;
typedef struct { char pad[0x1c8]; HksObject registry; } HksGlobal;
typedef struct { char pad[0x18]; void* m_func; } HksCallFrame;
}
typedef struct {
    char pad0[0x10]; hks::HksGlobal* m_global; char pad1[0x30];
    hks::ApiStack m_apistack; char pad2[0x18];
    hks::HksObject globals; hks::HksObject m_cEnv; char pad3[0x70];
} lua_State;
// src: PC_PDB_2019 0x141a540c0
int hksi_lua_type(lua_State* s, int index)
{
    hks::HksObject* o;
    if (index > -10000) {
        if (index > 0) {
            o = s->m_apistack.base - 1 + index;
            if (o >= s->m_apistack.top) { goto invalid; }
        } else {
            if (index >= 0) { goto invalid; }
            o = s->m_apistack.top + index;
            if (o < s->m_apistack.base) { goto invalid; }
        }
    } else if (index == -10000) {
        o = &s->m_global->registry;
    } else if (index == -10002) {
        o = &s->globals;
    } else if (index == -10001) {
        hks::HksObject* frame = *(hks::HksObject**)((char*)s->m_apistack.base - 8);
        void* env = ((hks::HksCallFrame*)frame)->m_func;
        o = &s->m_cEnv;
        o->type = 5;
        s->m_cEnv.value = env;
    } else {
        int n = -10003 - index;
        hks::HksObject* frame = *(hks::HksObject**)((char*)s->m_apistack.base - 8);
        o = frame + n + 3;
    }
    int t = o->type & 0xf;
    return ((unsigned)(t - 9) > 1) ? t : 6;
invalid:
    return -1;
}
}
}   // namespace ns_hkbInternal_hksi_lua_type

// @f4 0x141a54180
namespace ns_hkbInternal_hksi_lua_xmove {
struct Container
{
    uint8_t unk00[0x48];
    uint8_t* end;
};

void hkbInternal_hksi_lua_xmove(Container* dest, Container* src, int count)
{
    if (dest == src)
        return;

    uint8_t* destEnd = dest->end;
    uint8_t* srcEnd = src->end;
    int64_t n = count;
    uint64_t bytes = (uint64_t)n << 4;

    uint8_t* source = destEnd - bytes;
    uint8_t* target = srcEnd;

    for (int64_t i = n; i != 0; --i)
    {
        *(uint64_t*)target = *(uint64_t*)source;
        *(uint64_t*)(target + 8) = *(uint64_t*)(source + 8);
        source += 0x10;
        target += 0x10;
    }

    src->end += bytes;
    dest->end -= bytes;
}
}   // namespace ns_hkbInternal_hksi_lua_xmove

// @f4 0x141a541e0
namespace ns_hkbInternal_hkss_memoryCopy {
// src: PC_PDB_2019 0x141a541e0
// hkbInternal::hkss_memoryCopy
// Copies numBytes from source to destination.

namespace hkbInternal
{

void hkss_memoryCopy(char* __restrict destination, char const* __restrict source, unsigned __int64 numBytes)
{
	memcpy(destination, source, numBytes);
}

}   // namespace hkbInternal
}   // namespace ns_hkbInternal_hkss_memoryCopy

// @f4 0x141a54200
namespace ns_hkbInternal_hkss_objectCopy {
// src: PC_PDB_2019 0x141a54200
// hkbInternal::hkss_objectCopy (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): copies script objects.

namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::HksValue)
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // src: PC_PDB_2019 (hkbInternal::HksObject, 16 bytes)
    struct HksObject
    {
        unsigned int t;    // 00
        HksValue v;        // 08
    };

    void hkss_objectCopy(HksObject* __restrict destination, const HksObject* __restrict source, unsigned __int64 numObjects)
    {
        for (unsigned __int64 i = 0; i < numObjects; ++i)
            destination[i] = source[i];
    }
}
}   // namespace ns_hkbInternal_hkss_objectCopy

// @f4 0x141a54260
namespace ns_hkbInternal_hks_GettableProfiler_NodeB_inc {
namespace hkbInternal {

struct HksGlobal
{
    void* (*m_alloc)(void* ud, void* ptr, size_t osize, size_t nsize);     // 0x00
    void* m_ud;                                                           // 0x08
};

struct lua_State
{
    char header[0x10];
    HksGlobal* m_global;    // 0x10
};

namespace hks {

struct GettableProfiler
{
    struct NodeC
    {
        NodeC() throw() { for (int i = 0; i < 14; ++i) m_counts[i] = 0; }
        uint64_t m_counts[14];
    };

    struct NodeB
    {
        void inc(lua_State* s, unsigned int b, bool hasMt, unsigned int c);

        NodeC* m_children[14];
        uint64_t m_mtFreq[14];
    };
};

// src: PC_PDB_2019 0x141a54260
void GettableProfiler::NodeB::inc(lua_State* s, unsigned int b, bool hasMt, unsigned int c)
{
    if (!m_children[b])
    {
        NodeC* memory = (NodeC*)s->m_global->m_alloc(s->m_global->m_ud, 0, 0, sizeof(NodeC));
        NodeC* node = memory ? new (memory) NodeC() : 0;
        m_children[b] = node;
    }
    if (hasMt)
        ++m_mtFreq[b];
    ++m_children[b]->m_counts[c];
}

}
}
}   // namespace ns_hkbInternal_hks_GettableProfiler_NodeB_inc

// @f4 0x141a542f0
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_short_16_2_increment {
namespace hkbInternal
{
    struct lua_State;

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a542f0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template unsigned short& HksDynamicVector<unsigned short, 16, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_short_16_2_increment

// @f4 0x141a54390
namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_increment {
namespace hkbInternal
{
    struct lua_State;


    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54390
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template unsigned int& HksDynamicVector<unsigned int, 256, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_increment

// @f4 0x141a54470
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_increment {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { struct Method; }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54470
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::Method*& HksDynamicVector<hks::Method*, 8, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_hks_Method_8_2_increment

// @f4 0x141a54510
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal {
namespace hkbInternal {
struct lua_State;
namespace hks {
enum AllocTypes {};
void* getMemoryNoHeader(lua_State* state, size_t size, AllocTypes type);
namespace Preprocessor {
struct Action { char data[48]; };
}
template <typename T, int N, int M>
class HksDynamicVector {
public:
    struct Node {
        char buffer[N * 48];
        T* begin;
        Node* next;
        Node* prev;
    };
    T& increment();
    lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;
};

// src: PC_PDB_2019 0x141a54510
template <typename T, int N, int M>
T& HksDynamicVector<T, N, M>::increment()
{
    T* current = m_bufferNextPlace;
    m_bufferCurrentPlace = current;
    m_bufferNextPlace = current + 1;
    Node* node = m_currentNode;
    if (m_bufferNextPlace >= (T*)((char*)node->begin + N * 48)) {
        if (node->next) {
            m_currentNode = node->next;
        } else {
            Node* fresh = (Node*)getMemoryNoHeader(m_state, sizeof(Node), (AllocTypes)33);
            Node* result;
            if (fresh) {
                Node* last = m_currentNode;
                fresh->begin = (T*)fresh;
                fresh->next = 0;
                fresh->prev = last;
                last->next = fresh;
                result = fresh;
            } else {
                result = 0;
            }
            m_storageSize += N;
            m_currentNode = result;
        }
        m_bufferNextPlace = m_currentNode->begin;
    }
    ++m_size;
    return *current;
}
template class HksDynamicVector<Preprocessor::Action, 32, 2>;
}
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal

// @f4 0x141a545f0
namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_increment {
namespace hkbInternal
{
    struct lua_State;

    struct HksObject { uint64_t unk00; uint64_t unk08; };

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a545f0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template HksObject& HksDynamicVector<HksObject, 32, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_increment

// @f4 0x141a546d0
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_2 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace Method { struct LocalInfo { uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a546d0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::Method::LocalInfo& HksDynamicVector<hks::Method::LocalInfo, 16, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_2

// @f4 0x141a547b0
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_3 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { struct NamePart { uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a547b0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::NamePart& HksDynamicVector<hks::CodeGenerator::NamePart, 4, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_3

// @f4 0x141a54850
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_4 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace Preprocessor { struct Statement { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8; uint64_t unkC0; uint64_t unkC8; uint64_t unkD0; uint64_t unkD8; uint64_t unkE0; uint64_t unkE8; uint64_t unkF0; uint64_t unkF8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8; uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8; uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8; uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8; uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8; uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0; uint64_t unk5F8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54850
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::Preprocessor::Statement& HksDynamicVector<hks::Preprocessor::Statement, 4, 1>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_4

// @f4 0x141a54930
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_5 {
namespace hkbInternal
{
    struct lua_State;

    struct hksInstruction { uint32_t unk00; };

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54930
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hksInstruction& HksDynamicVector<hksInstruction, 256, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_5

// @f4 0x141a54a10
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_6 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class BlockState { public: uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54a10
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::BlockState& HksDynamicVector<hks::CodeGenerator::BlockState, 16, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_6

// @f4 0x141a54af0
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_7 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class ConstructorState { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8; uint64_t unkC0; uint64_t unkC8; uint64_t unkD0; uint64_t unkD8; uint64_t unkE0; uint64_t unkE8; uint64_t unkF0; uint64_t unkF8; uint64_t unk100; uint64_t unk108; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54af0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::ConstructorState& HksDynamicVector<hks::CodeGenerator::ConstructorState, 4, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_7

// @f4 0x141a54bd0
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_8 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class ExpDescription { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54bd0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::ExpDescription& HksDynamicVector<hks::CodeGenerator::ExpDescription, 4, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_8

// @f4 0x141a54cb0
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_9 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class ExpDescription { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54cb0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::ExpDescription& HksDynamicVector<hks::CodeGenerator::ExpDescription, 8, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_9

// @f4 0x141a54d90
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_10 {
namespace hkbInternal {

struct lua_State;

namespace hks {

enum AllocTypes {
    ALLOC_TYPE_CODEGEN = 0x21
};

void* getMemoryNoHeader(hkbInternal::lua_State* state, size_t size, AllocTypes type);

class CodeGenerator {
public:
    class FunctionGenerationState {
    public:
        class ExpListEntry {
        public:
            char m_storage[344];
        };
    };
};

template <typename T, int N, int Growth>
class HksDynamicVector {
public:
    struct Node {
        T m_data[N];
        T* m_buffer;
        Node* m_next;
        Node* m_prev;

        explicit Node(Node* prev)
            : m_buffer(m_data), m_next(nullptr), m_prev(prev) {
            prev->m_next = this;
        }
    };

    hkbInternal::lua_State* m_state;
    Node m_stackNode;
    Node* m_firstNode;
    Node* m_currentNode;
    T* m_bufferCurrentPlace;
    T* m_bufferNextPlace;
    unsigned int m_size;
    unsigned int m_storageSize;

    T& increment();
};

// src: PC_PDB_2019 0x141a54d90
template <>
CodeGenerator::FunctionGenerationState::ExpListEntry&
HksDynamicVector<CodeGenerator::FunctionGenerationState::ExpListEntry, 4, 2>::increment() {
    CodeGenerator::FunctionGenerationState::ExpListEntry* ret = m_bufferNextPlace;
    m_bufferCurrentPlace = ret;
    m_bufferNextPlace = ret + 1;
    if (m_bufferNextPlace >= m_currentNode->m_buffer + 4) {
        if (m_currentNode->m_next != nullptr) {
            m_currentNode = m_currentNode->m_next;
        } else {
            void* mem = getMemoryNoHeader(m_state, sizeof(Node), ALLOC_TYPE_CODEGEN);
            Node* newNode = mem ? new (mem) Node(m_currentNode) : nullptr;
            m_storageSize += 4;
            m_currentNode = newNode;
        }
        m_bufferNextPlace = m_currentNode->m_buffer;
    }
    ++m_size;
    return *ret;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_10

// @f4 0x141a54e70
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_11 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class FunctionGenerationState { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0; uint64_t unkA8; uint64_t unkB0; uint64_t unkB8; uint64_t unkC0; uint64_t unkC8; uint64_t unkD0; uint64_t unkD8; uint64_t unkE0; uint64_t unkE8; uint64_t unkF0; uint64_t unkF8; uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198; uint64_t unk1A0; uint64_t unk1A8; uint64_t unk1B0; uint64_t unk1B8; uint64_t unk1C0; uint64_t unk1C8; uint64_t unk1D0; uint64_t unk1D8; uint64_t unk1E0; uint64_t unk1E8; uint64_t unk1F0; uint64_t unk1F8; uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288; uint64_t unk290; uint64_t unk298; uint64_t unk2A0; uint64_t unk2A8; uint64_t unk2B0; uint64_t unk2B8; uint64_t unk2C0; uint64_t unk2C8; uint64_t unk2D0; uint64_t unk2D8; uint64_t unk2E0; uint64_t unk2E8; uint64_t unk2F0; uint64_t unk2F8; uint64_t unk300; uint64_t unk308; uint64_t unk310; uint64_t unk318; uint64_t unk320; uint64_t unk328; uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint64_t unk350; uint64_t unk358; uint64_t unk360; uint64_t unk368; uint64_t unk370; uint64_t unk378; uint64_t unk380; uint64_t unk388; uint64_t unk390; uint64_t unk398; uint64_t unk3A0; uint64_t unk3A8; uint64_t unk3B0; uint64_t unk3B8; uint64_t unk3C0; uint64_t unk3C8; uint64_t unk3D0; uint64_t unk3D8; uint64_t unk3E0; uint64_t unk3E8; uint64_t unk3F0; uint64_t unk3F8; uint64_t unk400; uint64_t unk408; uint64_t unk410; uint64_t unk418; uint64_t unk420; uint64_t unk428; uint64_t unk430; uint64_t unk438; uint64_t unk440; uint64_t unk448; uint64_t unk450; uint64_t unk458; uint64_t unk460; uint64_t unk468; uint64_t unk470; uint64_t unk478; uint64_t unk480; uint64_t unk488; uint64_t unk490; uint64_t unk498; uint64_t unk4A0; uint64_t unk4A8; uint64_t unk4B0; uint64_t unk4B8; uint64_t unk4C0; uint64_t unk4C8; uint64_t unk4D0; uint64_t unk4D8; uint64_t unk4E0; uint64_t unk4E8; uint64_t unk4F0; uint64_t unk4F8; uint64_t unk500; uint64_t unk508; uint64_t unk510; uint64_t unk518; uint64_t unk520; uint64_t unk528; uint64_t unk530; uint64_t unk538; uint64_t unk540; uint64_t unk548; uint64_t unk550; uint64_t unk558; uint64_t unk560; uint64_t unk568; uint64_t unk570; uint64_t unk578; uint64_t unk580; uint64_t unk588; uint64_t unk590; uint64_t unk598; uint64_t unk5A0; uint64_t unk5A8; uint64_t unk5B0; uint64_t unk5B8; uint64_t unk5C0; uint64_t unk5C8; uint64_t unk5D0; uint64_t unk5D8; uint64_t unk5E0; uint64_t unk5E8; uint64_t unk5F0; uint64_t unk5F8; uint64_t unk600; uint64_t unk608; uint64_t unk610; uint64_t unk618; uint64_t unk620; uint64_t unk628; uint64_t unk630; uint64_t unk638; uint64_t unk640; uint64_t unk648; uint64_t unk650; uint64_t unk658; uint64_t unk660; uint64_t unk668; uint64_t unk670; uint64_t unk678; uint64_t unk680; uint64_t unk688; uint64_t unk690; uint64_t unk698; uint64_t unk6A0; uint64_t unk6A8; uint64_t unk6B0; uint64_t unk6B8; uint64_t unk6C0; uint64_t unk6C8; uint64_t unk6D0; uint64_t unk6D8; uint64_t unk6E0; uint64_t unk6E8; uint64_t unk6F0; uint64_t unk6F8; uint64_t unk700; uint64_t unk708; uint64_t unk710; uint64_t unk718; uint64_t unk720; uint64_t unk728; uint64_t unk730; uint64_t unk738; uint64_t unk740; uint64_t unk748; uint64_t unk750; uint64_t unk758; uint64_t unk760; uint64_t unk768; uint64_t unk770; uint64_t unk778; uint64_t unk780; uint64_t unk788; uint64_t unk790; uint64_t unk798; uint64_t unk7A0; uint64_t unk7A8; uint64_t unk7B0; uint64_t unk7B8; uint64_t unk7C0; uint64_t unk7C8; uint64_t unk7D0; uint64_t unk7D8; uint64_t unk7E0; uint64_t unk7E8; uint64_t unk7F0; uint64_t unk7F8; uint64_t unk800; uint64_t unk808; uint64_t unk810; uint64_t unk818; uint64_t unk820; uint64_t unk828; uint64_t unk830; uint64_t unk838; uint64_t unk840; uint64_t unk848; uint64_t unk850; uint64_t unk858; uint64_t unk860; uint64_t unk868; uint64_t unk870; uint64_t unk878; uint64_t unk880; uint64_t unk888; uint64_t unk890; uint64_t unk898; uint64_t unk8A0; uint64_t unk8A8; uint64_t unk8B0; uint64_t unk8B8; uint64_t unk8C0; uint64_t unk8C8; uint64_t unk8D0; uint64_t unk8D8; uint64_t unk8E0; uint64_t unk8E8; uint64_t unk8F0; uint64_t unk8F8; uint64_t unk900; uint64_t unk908; uint64_t unk910; uint64_t unk918; uint64_t unk920; uint64_t unk928; uint64_t unk930; uint64_t unk938; uint64_t unk940; uint64_t unk948; uint64_t unk950; uint64_t unk958; uint64_t unk960; uint64_t unk968; uint64_t unk970; uint64_t unk978; uint64_t unk980; uint64_t unk988; uint64_t unk990; uint64_t unk998; uint64_t unk9A0; uint64_t unk9A8; uint64_t unk9B0; uint64_t unk9B8; uint64_t unk9C0; uint64_t unk9C8; uint64_t unk9D0; uint64_t unk9D8; uint64_t unk9E0; uint64_t unk9E8; uint64_t unk9F0; uint64_t unk9F8; uint64_t unkA00; uint64_t unkA08; uint64_t unkA10; uint64_t unkA18; uint64_t unkA20; uint64_t unkA28; uint64_t unkA30; uint64_t unkA38; uint64_t unkA40; uint64_t unkA48; uint64_t unkA50; uint64_t unkA58; uint64_t unkA60; uint64_t unkA68; uint64_t unkA70; uint64_t unkA78; uint64_t unkA80; uint64_t unkA88; uint64_t unkA90; uint64_t unkA98; uint64_t unkAA0; uint64_t unkAA8; uint64_t unkAB0; uint64_t unkAB8; uint64_t unkAC0; uint64_t unkAC8; uint64_t unkAD0; uint64_t unkAD8; uint64_t unkAE0; uint64_t unkAE8; uint64_t unkAF0; uint64_t unkAF8; uint64_t unkB00; uint64_t unkB08; uint64_t unkB10; uint64_t unkB18; uint64_t unkB20; uint64_t unkB28; uint64_t unkB30; uint64_t unkB38; uint64_t unkB40; uint64_t unkB48; uint64_t unkB50; uint64_t unkB58; uint64_t unkB60; uint64_t unkB68; uint64_t unkB70; uint64_t unkB78; uint64_t unkB80; uint64_t unkB88; uint64_t unkB90; uint64_t unkB98; uint64_t unkBA0; uint64_t unkBA8; uint64_t unkBB0; uint64_t unkBB8; uint64_t unkBC0; uint64_t unkBC8; uint64_t unkBD0; uint64_t unkBD8; uint64_t unkBE0; uint64_t unkBE8; uint64_t unkBF0; uint64_t unkBF8; uint64_t unkC00; uint64_t unkC08; uint64_t unkC10; uint64_t unkC18; uint64_t unkC20; uint64_t unkC28; uint64_t unkC30; uint64_t unkC38; uint64_t unkC40; uint64_t unkC48; uint64_t unkC50; uint64_t unkC58; uint64_t unkC60; uint64_t unkC68; uint64_t unkC70; uint64_t unkC78; uint64_t unkC80; uint64_t unkC88; uint64_t unkC90; uint64_t unkC98; uint64_t unkCA0; uint64_t unkCA8; uint64_t unkCB0; uint64_t unkCB8; uint64_t unkCC0; uint64_t unkCC8; uint64_t unkCD0; uint64_t unkCD8; uint64_t unkCE0; uint64_t unkCE8; uint64_t unkCF0; uint64_t unkCF8; uint64_t unkD00; uint64_t unkD08; uint64_t unkD10; uint64_t unkD18; uint64_t unkD20; uint64_t unkD28; uint64_t unkD30; uint64_t unkD38; uint64_t unkD40; uint64_t unkD48; uint64_t unkD50; uint64_t unkD58; uint64_t unkD60; uint64_t unkD68; uint64_t unkD70; uint64_t unkD78; uint64_t unkD80; uint64_t unkD88; uint64_t unkD90; uint64_t unkD98; uint64_t unkDA0; uint64_t unkDA8; uint64_t unkDB0; uint64_t unkDB8; uint64_t unkDC0; uint64_t unkDC8; uint64_t unkDD0; uint64_t unkDD8; uint64_t unkDE0; uint64_t unkDE8; uint64_t unkDF0; uint64_t unkDF8; uint64_t unkE00; uint64_t unkE08; uint64_t unkE10; uint64_t unkE18; uint64_t unkE20; uint64_t unkE28; uint64_t unkE30; uint64_t unkE38; uint64_t unkE40; uint64_t unkE48; uint64_t unkE50; uint64_t unkE58; uint64_t unkE60; uint64_t unkE68; uint64_t unkE70; uint64_t unkE78; uint64_t unkE80; uint64_t unkE88; uint64_t unkE90; uint64_t unkE98; uint64_t unkEA0; uint64_t unkEA8; uint64_t unkEB0; uint64_t unkEB8; uint64_t unkEC0; uint64_t unkEC8; uint64_t unkED0; uint64_t unkED8; uint64_t unkEE0; uint64_t unkEE8; uint64_t unkEF0; uint64_t unkEF8; uint64_t unkF00; uint64_t unkF08; uint64_t unkF10; uint64_t unkF18; uint64_t unkF20; uint64_t unkF28; uint64_t unkF30; uint64_t unkF38; uint64_t unkF40; uint64_t unkF48; uint64_t unkF50; uint64_t unkF58; uint64_t unkF60; uint64_t unkF68; uint64_t unkF70; uint64_t unkF78; uint64_t unkF80; uint64_t unkF88; uint64_t unkF90; uint64_t unkF98; uint64_t unkFA0; uint64_t unkFA8; uint64_t unkFB0; uint64_t unkFB8; uint64_t unkFC0; uint64_t unkFC8; uint64_t unkFD0; uint64_t unkFD8; uint64_t unkFE0; uint64_t unkFE8; uint64_t unkFF0; uint64_t unkFF8; uint64_t unk1000; uint64_t unk1008; uint64_t unk1010; uint64_t unk1018; uint64_t unk1020; uint64_t unk1028; uint64_t unk1030; uint64_t unk1038; uint64_t unk1040; uint64_t unk1048; uint64_t unk1050; uint64_t unk1058; uint64_t unk1060; uint64_t unk1068; uint64_t unk1070; uint64_t unk1078; uint64_t unk1080; uint64_t unk1088; uint64_t unk1090; uint64_t unk1098; uint64_t unk10A0; uint64_t unk10A8; uint64_t unk10B0; uint64_t unk10B8; uint64_t unk10C0; uint64_t unk10C8; uint64_t unk10D0; uint64_t unk10D8; uint64_t unk10E0; uint64_t unk10E8; uint64_t unk10F0; uint64_t unk10F8; uint64_t unk1100; uint64_t unk1108; uint64_t unk1110; uint64_t unk1118; uint64_t unk1120; uint64_t unk1128; uint64_t unk1130; uint64_t unk1138; uint64_t unk1140; uint64_t unk1148; uint64_t unk1150; uint64_t unk1158; uint64_t unk1160; uint64_t unk1168; uint64_t unk1170; uint64_t unk1178; uint64_t unk1180; uint64_t unk1188; uint64_t unk1190; uint64_t unk1198; uint64_t unk11A0; uint64_t unk11A8; uint64_t unk11B0; uint64_t unk11B8; uint64_t unk11C0; uint64_t unk11C8; uint64_t unk11D0; uint64_t unk11D8; uint64_t unk11E0; uint64_t unk11E8; uint64_t unk11F0; uint64_t unk11F8; uint64_t unk1200; uint64_t unk1208; uint64_t unk1210; uint64_t unk1218; uint64_t unk1220; uint64_t unk1228; uint64_t unk1230; uint64_t unk1238; uint64_t unk1240; uint64_t unk1248; uint64_t unk1250; uint64_t unk1258; uint64_t unk1260; uint64_t unk1268; uint64_t unk1270; uint64_t unk1278; uint64_t unk1280; uint64_t unk1288; uint64_t unk1290; uint64_t unk1298; uint64_t unk12A0; uint64_t unk12A8; uint64_t unk12B0; uint64_t unk12B8; uint64_t unk12C0; uint64_t unk12C8; uint64_t unk12D0; uint64_t unk12D8; uint64_t unk12E0; uint64_t unk12E8; uint64_t unk12F0; uint64_t unk12F8; uint64_t unk1300; uint64_t unk1308; uint64_t unk1310; uint64_t unk1318; uint64_t unk1320; uint64_t unk1328; uint64_t unk1330; uint64_t unk1338; uint64_t unk1340; uint64_t unk1348; uint64_t unk1350; uint64_t unk1358; uint64_t unk1360; uint64_t unk1368; uint64_t unk1370; uint64_t unk1378; uint64_t unk1380; uint64_t unk1388; uint64_t unk1390; uint64_t unk1398; uint64_t unk13A0; uint64_t unk13A8; uint64_t unk13B0; uint64_t unk13B8; uint64_t unk13C0; uint64_t unk13C8; uint64_t unk13D0; uint64_t unk13D8; uint64_t unk13E0; uint64_t unk13E8; uint64_t unk13F0; uint64_t unk13F8; uint64_t unk1400; uint64_t unk1408; uint64_t unk1410; uint64_t unk1418; uint64_t unk1420; uint64_t unk1428; uint64_t unk1430; uint64_t unk1438; uint64_t unk1440; uint64_t unk1448; uint64_t unk1450; uint64_t unk1458; uint64_t unk1460; uint64_t unk1468; uint64_t unk1470; uint64_t unk1478; uint64_t unk1480; uint64_t unk1488; uint64_t unk1490; uint64_t unk1498; uint64_t unk14A0; uint64_t unk14A8; uint64_t unk14B0; uint64_t unk14B8; uint64_t unk14C0; uint64_t unk14C8; uint64_t unk14D0; uint64_t unk14D8; uint64_t unk14E0; uint64_t unk14E8; uint64_t unk14F0; uint64_t unk14F8; uint64_t unk1500; uint64_t unk1508; uint64_t unk1510; uint64_t unk1518; uint64_t unk1520; uint64_t unk1528; uint64_t unk1530; uint64_t unk1538; uint64_t unk1540; uint64_t unk1548; uint64_t unk1550; uint64_t unk1558; uint64_t unk1560; uint64_t unk1568; uint64_t unk1570; uint64_t unk1578; uint64_t unk1580; uint64_t unk1588; uint64_t unk1590; uint64_t unk1598; uint64_t unk15A0; uint64_t unk15A8; uint64_t unk15B0; uint64_t unk15B8; uint64_t unk15C0; uint64_t unk15C8; uint64_t unk15D0; uint64_t unk15D8; uint64_t unk15E0; uint64_t unk15E8; uint64_t unk15F0; uint64_t unk15F8; uint64_t unk1600; uint64_t unk1608; uint64_t unk1610; uint64_t unk1618; uint64_t unk1620; uint64_t unk1628; uint64_t unk1630; uint64_t unk1638; uint64_t unk1640; uint64_t unk1648; uint64_t unk1650; uint64_t unk1658; uint64_t unk1660; uint64_t unk1668; uint64_t unk1670; uint64_t unk1678; uint64_t unk1680; uint64_t unk1688; uint64_t unk1690; uint64_t unk1698; uint64_t unk16A0; uint64_t unk16A8; uint64_t unk16B0; uint64_t unk16B8; uint64_t unk16C0; uint64_t unk16C8; uint64_t unk16D0; uint64_t unk16D8; uint64_t unk16E0; uint64_t unk16E8; uint64_t unk16F0; uint64_t unk16F8; uint64_t unk1700; uint64_t unk1708; uint64_t unk1710; uint64_t unk1718; uint64_t unk1720; uint64_t unk1728; uint64_t unk1730; uint64_t unk1738; uint64_t unk1740; uint64_t unk1748; uint64_t unk1750; uint64_t unk1758; uint64_t unk1760; uint64_t unk1768; uint64_t unk1770; uint64_t unk1778; uint64_t unk1780; uint64_t unk1788; uint64_t unk1790; uint64_t unk1798; uint64_t unk17A0; uint64_t unk17A8; uint64_t unk17B0; uint64_t unk17B8; uint64_t unk17C0; uint64_t unk17C8; uint64_t unk17D0; uint64_t unk17D8; uint64_t unk17E0; uint64_t unk17E8; uint64_t unk17F0; uint64_t unk17F8; uint64_t unk1800; uint64_t unk1808; uint64_t unk1810; uint64_t unk1818; uint64_t unk1820; uint64_t unk1828; uint64_t unk1830; uint64_t unk1838; uint64_t unk1840; uint64_t unk1848; uint64_t unk1850; uint64_t unk1858; uint64_t unk1860; uint64_t unk1868; uint64_t unk1870; uint64_t unk1878; uint64_t unk1880; uint64_t unk1888; uint64_t unk1890; uint64_t unk1898; uint64_t unk18A0; uint64_t unk18A8; uint64_t unk18B0; uint64_t unk18B8; uint64_t unk18C0; uint64_t unk18C8; uint64_t unk18D0; uint64_t unk18D8; uint64_t unk18E0; uint64_t unk18E8; uint64_t unk18F0; uint64_t unk18F8; uint64_t unk1900; uint64_t unk1908; uint64_t unk1910; uint64_t unk1918; uint64_t unk1920; uint64_t unk1928; uint64_t unk1930; uint64_t unk1938; uint64_t unk1940; uint64_t unk1948; uint64_t unk1950; uint64_t unk1958; uint64_t unk1960; uint64_t unk1968; uint64_t unk1970; uint64_t unk1978; uint64_t unk1980; uint64_t unk1988; uint64_t unk1990; uint64_t unk1998; uint64_t unk19A0; uint64_t unk19A8; uint64_t unk19B0; uint64_t unk19B8; uint64_t unk19C0; uint64_t unk19C8; uint64_t unk19D0; uint64_t unk19D8; uint64_t unk19E0; uint64_t unk19E8; uint64_t unk19F0; uint64_t unk19F8; uint64_t unk1A00; uint64_t unk1A08; uint64_t unk1A10; uint64_t unk1A18; uint64_t unk1A20; uint64_t unk1A28; uint64_t unk1A30; uint64_t unk1A38; uint64_t unk1A40; uint64_t unk1A48; uint64_t unk1A50; uint64_t unk1A58; uint64_t unk1A60; uint64_t unk1A68; uint64_t unk1A70; uint64_t unk1A78; uint64_t unk1A80; uint64_t unk1A88; uint64_t unk1A90; uint64_t unk1A98; uint64_t unk1AA0; uint64_t unk1AA8; uint64_t unk1AB0; uint64_t unk1AB8; uint64_t unk1AC0; uint64_t unk1AC8; uint64_t unk1AD0; uint64_t unk1AD8; uint64_t unk1AE0; uint64_t unk1AE8; uint64_t unk1AF0; uint64_t unk1AF8; uint64_t unk1B00; uint64_t unk1B08; uint64_t unk1B10; uint64_t unk1B18; uint64_t unk1B20; uint64_t unk1B28; uint64_t unk1B30; uint64_t unk1B38; uint64_t unk1B40; uint64_t unk1B48; uint64_t unk1B50; uint64_t unk1B58; uint64_t unk1B60; uint64_t unk1B68; uint64_t unk1B70; uint64_t unk1B78; uint64_t unk1B80; uint64_t unk1B88; uint64_t unk1B90; uint64_t unk1B98; uint64_t unk1BA0; uint64_t unk1BA8; uint64_t unk1BB0; uint64_t unk1BB8; uint64_t unk1BC0; uint64_t unk1BC8; uint64_t unk1BD0; uint64_t unk1BD8; uint64_t unk1BE0; uint64_t unk1BE8; uint64_t unk1BF0; uint64_t unk1BF8; uint64_t unk1C00; uint64_t unk1C08; uint64_t unk1C10; uint64_t unk1C18; uint64_t unk1C20; uint64_t unk1C28; uint64_t unk1C30; uint64_t unk1C38; uint64_t unk1C40; uint64_t unk1C48; uint64_t unk1C50; uint64_t unk1C58; uint64_t unk1C60; uint64_t unk1C68; uint64_t unk1C70; uint64_t unk1C78; uint64_t unk1C80; uint64_t unk1C88; uint64_t unk1C90; uint64_t unk1C98; uint64_t unk1CA0; uint64_t unk1CA8; uint64_t unk1CB0; uint64_t unk1CB8; uint64_t unk1CC0; uint64_t unk1CC8; uint64_t unk1CD0; uint64_t unk1CD8; uint64_t unk1CE0; uint64_t unk1CE8; uint64_t unk1CF0; uint64_t unk1CF8; uint64_t unk1D00; uint64_t unk1D08; uint64_t unk1D10; uint64_t unk1D18; uint64_t unk1D20; uint64_t unk1D28; uint64_t unk1D30; uint64_t unk1D38; uint64_t unk1D40; uint64_t unk1D48; uint64_t unk1D50; uint64_t unk1D58; uint64_t unk1D60; uint64_t unk1D68; uint64_t unk1D70; uint64_t unk1D78; uint64_t unk1D80; uint64_t unk1D88; uint64_t unk1D90; uint64_t unk1D98; uint64_t unk1DA0; uint64_t unk1DA8; uint64_t unk1DB0; uint64_t unk1DB8; uint64_t unk1DC0; uint64_t unk1DC8; uint64_t unk1DD0; uint64_t unk1DD8; uint64_t unk1DE0; uint64_t unk1DE8; uint64_t unk1DF0; uint64_t unk1DF8; uint64_t unk1E00; uint64_t unk1E08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54e70
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::FunctionGenerationState& HksDynamicVector<hks::CodeGenerator::FunctionGenerationState, 4, 4>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_11

// @f4 0x141a54f50
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_12 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class LoopState { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a54f50
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::LoopState& HksDynamicVector<hks::CodeGenerator::LoopState, 4, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_12

// @f4 0x141a55010
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_13 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { namespace FunctionGenerationState { class TypeInfo { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; }; } } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a55010
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::FunctionGenerationState::TypeInfo& HksDynamicVector<hks::CodeGenerator::FunctionGenerationState::TypeInfo, 4, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_13

// @f4 0x141a550d0
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_14 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { namespace FunctionGenerationState { class TypeInfo { public: uint64_t unk00; uint64_t unk08; uint64_t unk10; }; } } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a550d0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::FunctionGenerationState::TypeInfo& HksDynamicVector<hks::CodeGenerator::FunctionGenerationState::TypeInfo, 16, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_14

// @f4 0x141a551b0
namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_15 {
namespace hkbInternal
{
    struct lua_State;

    namespace hks { namespace CodeGenerator { class UpvalueDescription { public: uint64_t unk00; uint64_t unk08; }; } }

    namespace hks
    {
        enum AllocTypes
        {
            HKS_MEMTYPE_DYNAMICVECTOR = 0x21
        };

        void* getMemoryNoHeader(lua_State* s, size_t size, AllocTypes type);

        template<class T, int N, int P>
        class HksDynamicVector
        {
        public:
            struct Chunk
            {
                Chunk(Chunk* prev) : m_items(m_data), m_next(0), m_prev(prev)
                {
                    prev->m_next = this;
                }

                T      m_data[N];
                T*     m_items;
                Chunk* m_next;
                Chunk* m_prev;
            };

            // Appends one slot and returns it; a new chunk is allocated when the current one is full.
            // src: PC_PDB_2019 0x141a551b0
            T& increment()
            {
                T* result = m_free;
                m_last = result;
                m_free = result + 1;
                if (m_free >= m_current->m_items + N)
                {
                    if (m_current->m_next)
                    {
                        m_current = m_current->m_next;
                    }
                    else
                    {
                        void* mem = getMemoryNoHeader(m_state, sizeof(Chunk), HKS_MEMTYPE_DYNAMICVECTOR);
                        Chunk* chunk = mem ? new (mem) Chunk(m_current) : 0;
                        m_capacity += N;
                        m_current = chunk;
                    }
                    m_free = m_current->m_items;
                }
                ++m_count;
                return *result;
            }

            lua_State* m_state;
            Chunk      m_firstChunk;
            Chunk*     m_head;
            Chunk*     m_current;
            T*         m_last;
            T*         m_free;
            int        m_count;
            int        m_capacity;
        };

        template hks::CodeGenerator::UpvalueDescription& HksDynamicVector<hks::CodeGenerator::UpvalueDescription, 8, 2>::increment();
    }
}
}   // namespace ns_hkbInternal_hks_HksDynamicVector_increment_hkbScriptInternal_15

// @f4 0x141a55410
namespace ns_hkbInternal_hks_InternString_init {
namespace hkbInternal { namespace hks {

struct InternString
{
    unsigned __int64 m_unk00;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[30];

    // src: PC_PDB_2019 0x141a55410
    void init(unsigned __int64 length, unsigned int hash, char const* data);
};

}}

extern "C" void* memcpy(void* dest, const void* src, unsigned __int64 count);

// src: PC_PDB_2019 0x141a55410
void hkbInternal::hks::InternString::init(unsigned __int64 length, unsigned int hash, char const* data)
{
    m_hash = hash;
    m_lengthbits = length;
    memcpy(m_data, data, length);
    m_data[length] = 0;
}
}   // namespace ns_hkbInternal_hks_InternString_init
