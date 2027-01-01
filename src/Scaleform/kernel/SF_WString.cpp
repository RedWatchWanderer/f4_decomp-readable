// Functions of Scaleform/kernel/SF_WString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "types/Scaleform_MemoryHeap.h"
#include "layout/WStringBuffer.h"
#include "layout/WStringBuffer_ReserveHeader.h"

// @f4 0x1422f6960  Scaleform/kernel/SF_WString.cpp:24
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

layout::WStringBuffer* Scaleform_WStringBuffer_ctor(layout::WStringBuffer* self,layout::WStringBuffer* other)
{
  char resize;

  self->pText = nullptr;
  self->Length = 0;
  self->Reserved.pBuffer = nullptr;
  self->Reserved.Size = 0;
  if (other->pText != 0) {
    resize = (char)Scaleform_WStringBuffer_Resize((uint64_t)(self), (uint64_t)(static_cast<int64_t>(other->Length) + 1));
    if (resize != '\0') {
      memcpy((void *)(self->pText), (const void *)(other->pText), (size_t)(static_cast<int64_t>(other->Length) * 2 + 2));
    }
  }
  return self;
}

// @f4 0x1422f69c0  Scaleform/kernel/SF_WString.cpp:32
namespace ns_Scaleform_WStringBuffer_dtor {
namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

struct Vtable {
    void* pad0[12];
    void (*Free)(void* self, void* arg);
};

struct WStringBuffer {
    void* pText;
    uint64_t Length;
    void* Reserved_pBuffer;
};

void Scaleform_WStringBuffer_dtor(WStringBuffer* self)
{
    void* value = self->pText;
    if (value == self->Reserved_pBuffer || value == 0)
        return;

    void* global = Scaleform_Memory_pGlobalHeap;
    Vtable* vtable = *(Vtable**)global;
    vtable->Free(global, value);
}
}   // namespace ns_Scaleform_WStringBuffer_dtor

// @f4 0x1422f69e0  Scaleform/kernel/SF_WString.cpp:66
extern uint64_t Scaleform_SFwcslen(uint64_t);
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

layout::WStringBuffer* Scaleform_WStringBuffer_operator_assign_SF_WString(layout::WStringBuffer* argument1,layout::WStringBuffer* argument2)
{
  uint64_t text;
  char resize;
  int64_t value3;

  value3 = argument2->Length;
  text = reinterpret_cast<uint64_t>(argument2->pText);
  if (value3 == -1) {
    value3 = Scaleform_SFwcslen((uint64_t)(text));
  }
  resize = (char)Scaleform_WStringBuffer_Resize((uint64_t)(argument1), (uint64_t)(value3));
  if ((resize != '\0') && (value3 != 0)) {
    memcpy((void *)(argument1->pText), (const void *)(text), (size_t)(value3 * 2 + 2));
  }
  return argument1;
}

// @f4 0x1422f6a50  Scaleform/kernel/SF_WString.cpp:72
extern void Scaleform_UTF8Util_DecodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_String_GetLength(uint64_t);
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

layout::WStringBuffer* Scaleform_WStringBuffer_operator_assign_String(layout::WStringBuffer* argument1,uint64_t *argument2)
{
  char resize;
  int64_t length;

  length = Scaleform_String_GetLength((uint64_t)(argument2));
  resize = (char)Scaleform_WStringBuffer_Resize((uint64_t)(argument1), (uint64_t)(length));
  if ((resize != '\0') && (length != 0)) {
    Scaleform_UTF8Util_DecodeString((uint64_t)(argument1->pText), (uint64_t)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  }
  return argument1;
}

// @f4 0x1422f6ac0  Scaleform/kernel/SF_WString.cpp:80
namespace ns_Scaleform_WStringBuffer_operator_assign_char {
struct Scaleform_WStringBuffer;

struct Scaleform_WStringBuffer
{
    void* pText; // +0x0
};

void Scaleform_UTF8Util_DecodeString(void*, void*, __int64);
void* Scaleform_UTF8Util_GetLength(void*, __int64);
unsigned char Scaleform_WStringBuffer_Resize(void*, void*);

void* Scaleform_WStringBuffer_operator_assign_char(Scaleform_WStringBuffer* apArg1, void* putf8str)
{
    void* result = Scaleform_UTF8Util_GetLength(putf8str, -1);
    unsigned char result2 = Scaleform_WStringBuffer_Resize(apArg1, result);
    if (result2 != 0)
    {
        if (result != 0)
        {
            Scaleform_UTF8Util_DecodeString(apArg1->pText, putf8str, -1);
        }
    }
    return apArg1;
}
}   // namespace ns_Scaleform_WStringBuffer_operator_assign_char

// @f4 0x1422f6b20  Scaleform/kernel/SF_WString.cpp:88
namespace ns_Scaleform_WStringBuffer_operator_assign_wchar_t {
uint64_t Scaleform_SFwcslen(const uint16_t* str);
bool Scaleform_WStringBuffer_Resize(void* string, uint64_t length);

struct Scaleform_WStringBuffer
{
    uint16_t* pText;
};

static inline uint64_t CountChars(const uint16_t* str)
{
    uint64_t length = 0;
    while (*str != 0)
    {
        ++str;
        ++length;
    }
    return length;
}

Scaleform_WStringBuffer* Scaleform_WStringBuffer_operator_assign_wchar_t(Scaleform_WStringBuffer* string, const uint16_t* pstr)
{
    uint64_t length = CountChars(pstr);

    if (length == 0xFFFFFFFFFFFFFFFFULL)
        length = Scaleform_SFwcslen(pstr);

    if (Scaleform_WStringBuffer_Resize(string, length) && length != 0)
        memcpy(string->pText, pstr, length * 2 + 2);

    return string;
}
}   // namespace ns_Scaleform_WStringBuffer_operator_assign_wchar_t

// @f4 0x1422f6ba0  Scaleform/kernel/SF_WString.cpp:38
namespace ns_Scaleform_WStringBuffer_Resize {
namespace Scaleform {
class WStringBuffer;
}
namespace Scaleform {
class WStringBuffer {
public:
    bool Resize(unsigned __int64 size);
};
}

namespace Scaleform { class MemoryHeap; }
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// src: PC_PDB_2019 0x1422f6ba0
bool Scaleform::WStringBuffer::Resize(unsigned __int64 size)
{
    uint8_t *self = (uint8_t *)this;
    int64_t oldText;
    int64_t memory;

    if ((size > *(uint64_t *)(self + 8)) && (size >= *(uint64_t *)(self + 0x18))) {
        memory = (int64_t)((::Scaleform::MemoryHeap *)Scaleform_Memory_pGlobalHeap)->Alloc(size * 2 + 2, nullptr);
        if (memory != 0) {
            if (*(int64_t *)self != 0) {
                memcpy((void *)(memory),(const void *)(*(int64_t *)self),*(int64_t *)(self + 8) * 2 + 2);
            }
            *(uint16_t *)(memory + size * 2) = 0;
            oldText = *(int64_t *)self;
            if ((oldText != *(int64_t *)(self + 0x10)) && (oldText != 0)) {
                ((::Scaleform::MemoryHeap *)Scaleform_Memory_pGlobalHeap)->Free((void *)oldText);
            }
            *(int64_t *)self = memory;
            *(uint64_t *)(self + 8) = size;
            return true;
        }
        return false;
    }
    if (*(int64_t *)self != 0) {
        *(uint16_t *)(*(int64_t *)self + size * 2) = 0;
    }
    *(uint64_t *)(self + 8) = size;
    return true;
}
}   // namespace ns_Scaleform_WStringBuffer_Resize

// @f4 0x1422f6c70  Scaleform/kernel/SF_WString.cpp:97
extern void Scaleform_UTF8Util_DecodeString(uint64_t, uint64_t, uint64_t);
extern uint64_t Scaleform_UTF8Util_GetLength(uint64_t, uint64_t);
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_WStringBuffer_SetString_char(layout::WStringBuffer* self,int64_t putf8str,int64_t utf8Sz)
{
  uint64_t length;
  char resize;

  if (utf8Sz == -1) {
    utf8Sz = -1;
    do {
      utf8Sz = utf8Sz + 1;
    } while (*(char *)(putf8str + utf8Sz) != '\0');
  }
  length = Scaleform_UTF8Util_GetLength((uint64_t)(putf8str), (uint64_t)(utf8Sz));
  resize = (char)Scaleform_WStringBuffer_Resize((uint64_t)(self), (uint64_t)(length));
  if ((resize != '\0') && (utf8Sz != 0)) {
    Scaleform_UTF8Util_DecodeString((uint64_t)(self->pText), (uint64_t)(putf8str), (uint64_t)(utf8Sz));
  }
  return;
}

// @f4 0x1422f6ce0  Scaleform/kernel/SF_WString.cpp:106
extern uint64_t Scaleform_SFwcslen(uint64_t);
extern uint64_t Scaleform_WStringBuffer_Resize(uint64_t, uint64_t);

void Scaleform_WStringBuffer_SetString_wchar_t(layout::WStringBuffer* self,uint64_t pstr,int64_t length)
{
  char resize;

  if (length == -1) {
    length = Scaleform_SFwcslen((uint64_t)(pstr));
  }
  resize = (char)Scaleform_WStringBuffer_Resize((uint64_t)(self), (uint64_t)(length));
  if ((resize != '\0') && (length != 0)) {
    memcpy((void *)(self->pText), (const void *)(pstr), (size_t)(length * 2 + 2));
  }
  return;
}

// @f4 0x1422f6d40  Scaleform/kernel/SF_WString.cpp:114
namespace ns_Scaleform_WStringBuffer_StripTrailingNewLines {
// void Scaleform::WStringBuffer::StripTrailingNewLines()
// src: PC_PDB_2019 0x1422f6d40
namespace Scaleform {

class WStringBuffer
{
public:
    wchar_t* pText;
    __int64 Length;
    void StripTrailingNewLines();
};

// src: PC_PDB_2019 0x1422f6d40
void WStringBuffer::StripTrailingNewLines()
{
    __int64 len = Length;
    if (len > 0 && pText[len - 1] == 0)
        --len;
    for (__int64 i = len - 1; i >= 0; --i)
    {
        if (pText[i] != '\n' && pText[i] != '\r')
            break;
        --Length;
        pText[i] = 0;
    }
}

}
}   // namespace ns_Scaleform_WStringBuffer_StripTrailingNewLines
