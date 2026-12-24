// Functions of Havok/common/visualize/hkServerDebugDisplayHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a93020
namespace ns_hkServerDebugDisplayHandler_displayLine {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeQuadVector4(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayLine(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,int argument6,uint32_t argument7)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x29));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(8));
    hkDisplaySerializeOStream_writeQuadVector4((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    hkDisplaySerializeOStream_writeQuadVector4((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument5));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument6));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument7));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayLine

// @f4 0x141a93100
namespace ns_hkServerDebugDisplayHandler_displayTriangle {
struct hkServerDebugDisplayHandler;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct hkServerDebugDisplayHandler
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    void* displayTriangle(Object6* a, Object2* b, Object3* c, Object4* color, int id, int tag, int apArg8);
};

struct Object2
{
    __m128 m0; // +0x0
};

struct Object3
{
    __m128 m0; // +0x0
};

struct Object4
{
    __m128 m0; // +0x0
};

struct Object5
{
    unsigned char m0; // +0x0
};

struct Object6
{
    int m0; // +0x0
};

struct StackObj90
{
};

struct StackObj20
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    inline StackObj20(const StackObj20& rhs_) : m0(rhs_.m0), m10(rhs_.m10), m20(rhs_.m20), m30(rhs_.m30) {  }
    StackObj20() {}
};


extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
void hkOArchive_write8u(void*, unsigned char);
extern "C" void hkOArchive_write32(void*, int);
void hkOArchive_write32u(void*, int);
void hkOArchive_write64u(void*, __int64);
Object5* hkOArchive_isOk(void*, void*);
void hkDisplaySerializeOStream_writeQuadVector4(void*, void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

static __forceinline void Help_1(StackObj20& tmp, __m128& value2, __m128& value3)
{
    tmp.m20 = value2;
    tmp.m30 = value3;
}

void* hkServerDebugDisplayHandler::displayTriangle(Object6* a, Object2* b, Object3* c, Object4* color, int id, int tag, int apArg8)
{
    StackObj20 tmp;
    StackObj90 tmp2;
    EnterCriticalSection(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m20);
    void* value6 = c;
    unsigned __int64 value7 = (unsigned __int64)b;
    if ((((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0) != 0)
    {
        __m128 value = c->m0;
        __m128 value2;
        value2 = color->m0;
        tmp.m0 = b->m0;
        __m128 value3 = b->m0;
        tmp.m10 = value;
        Help_1(tmp, value2, value3);

        void* cur2 = &tmp;
        __int64 cur = 3;
        do
        {
            hkOArchive_write32u(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, 0x29);
            hkOArchive_write8u(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, 8);
            hkDisplaySerializeOStream_writeQuadVector4(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, cur2);
            hkDisplaySerializeOStream_writeQuadVector4(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, (uint8_t*)cur2 + 0x10);
            hkOArchive_write32u(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, id);
            hkOArchive_write64u(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, (__int64)tag);
            auto t1 = (uint8_t*)this;
            hkOArchive_write32(((hkServerDebugDisplayHandler*)(t1 - 0x18))->m0, apArg8);
            cur = cur - 1;
            cur2 = (uint8_t*)cur2 + 0x10;
        } while ((cur) != 0);
        value6 = cur2;
        value7 = cur;
    }
    {
      unsigned char value8;
      if ((((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0) != 0 && ((hkOArchive_isOk(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m0, &tmp2))->m0) != 0)
      {
          value8 = 1;
      }
      else
      {
          value8 = 0;
      }
      LeaveCriticalSection(((hkServerDebugDisplayHandler*)((uint8_t*)this - 0x18))->m20);
      a->m0 = (value8 == 0);
    }
    return a;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayTriangle

// @f4 0x141a93250
namespace ns_hkServerDebugDisplayHandler_displayText {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t hkString_strLen(uint64_t);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write16u(uint64_t, uint64_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern void hkOArchive_writeRaw(uint64_t, uint64_t, uint32_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayText(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint32_t argument4, int argument5,uint32_t argument6)
{
  bool value1;
  uint32_t value2;
  char *value3;
  uint32_t value4;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (uint32_t)hkString_strLen((uint64_t)(argument3));
    value4 = 0xffff;
    if ((int)value2 < 0xffff) {
      value4 = value2;
    }
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value4 + 0x13));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(9));
    hkOArchive_write16u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(value4 & 0xffff));
    hkOArchive_writeRaw((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint32_t)(value4));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument4));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument5));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value3 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayText

// @f4 0x141a93340
namespace ns_hkServerDebugDisplayHandler_display3dText {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

struct Object
{
    void* m0;
    uint8_t pad8[0x18];
    void* m20;
};

struct hkVector4f
{
    float x;
    float y;
    float z;
};

struct hkResult
{
    int m_result;
    hkResult(int value) : m_result(value) {}
};

struct Object3
{
    uint8_t m0;
};

struct StackObj40
{
};

int hkString_strLen(const char* text);
void hkOArchive_write32u(void* archive, int size);
void hkOArchive_write8u(void* archive, uint8_t value);
void hkOArchive_write16u(void* archive, uint16_t length);
int hkOArchive_writeRaw(void* archive, const char* text, int length);
void hkOArchive_write32(void* archive, uint32_t value);
void hkOArchive_write64u(void* archive, int64_t value);
void hkOArchive_writeFloat32(void* archive, float value);
Object3* hkOArchive_isOk(void* archive, void* result);

class hkServerDebugDisplayHandler
{
public:
    hkResult display3dText(const char* text, const hkVector4f& pos, uint32_t color, int32_t arg1, uint32_t arg2);
};

hkResult hkServerDebugDisplayHandler::display3dText(const char* text, const hkVector4f& pos, uint32_t color, int32_t arg1, uint32_t arg2)
{
    StackObj40 tmp;

    EnterCriticalSection(((Object*)((uint8_t*)this - 0x18))->m20);

    if (((Object*)((uint8_t*)this - 0x18))->m0 != 0)
    {
        int textLength = hkString_strLen(text);
        int length = 0xffff;
        if (textLength < length)
            length = textLength;

        hkOArchive_write32u(((Object*)((uint8_t*)this - 0x18))->m0, length + 0x1f);
        hkOArchive_write8u(((Object*)((uint8_t*)this - 0x18))->m0, 0x11);
        hkOArchive_write16u(((Object*)((uint8_t*)this - 0x18))->m0, (uint16_t)length);
        hkOArchive_writeRaw(((Object*)((uint8_t*)this - 0x18))->m0, text, length);
        hkOArchive_write32(((Object*)((uint8_t*)this - 0x18))->m0, color);
        hkOArchive_write64u(((Object*)((uint8_t*)this - 0x18))->m0, (int64_t)arg1);
        hkOArchive_write32(((Object*)((uint8_t*)this - 0x18))->m0, arg2);
        hkOArchive_writeFloat32(((Object*)((uint8_t*)this - 0x18))->m0, pos.x);
        hkOArchive_writeFloat32(((Object*)((uint8_t*)this - 0x18))->m0, pos.y);
        hkOArchive_writeFloat32(((Object*)((uint8_t*)this - 0x18))->m0, pos.z);
    }

    bool ok;
    if (((Object*)((uint8_t*)this - 0x18))->m0 != 0)
    {
        Object3* status = hkOArchive_isOk(((Object*)((uint8_t*)this - 0x18))->m0, &tmp);
        if (status->m0 == 0)
            goto L_e5;
        ok = true;
    }
    else
    {
    L_e5:
        ok = false;
    }

    LeaveCriticalSection(((Object*)((uint8_t*)this - 0x18))->m20);

    int result = ok ? 0 : 1;
    return hkResult(result);
}
}   // namespace ns_hkServerDebugDisplayHandler_display3dText

// @f4 0x141a93460
namespace ns_hkServerDebugDisplayHandler_displayPoint2d {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkServerDebugDisplayHandler_displayPoint2d(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayPoint2d

// @f4 0x141a93470
namespace ns_hkServerDebugDisplayHandler_displayLine2d {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkServerDebugDisplayHandler_displayLine2d(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayLine2d

// @f4 0x141a93480
namespace ns_hkServerDebugDisplayHandler_displayTriangle2d {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkServerDebugDisplayHandler_displayTriangle2d(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayTriangle2d

// @f4 0x141a93490
namespace ns_hkServerDebugDisplayHandler_displayText2d {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkServerDebugDisplayHandler_displayText2d(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayText2d

// @f4 0x141a934a0
namespace ns_hkServerDebugDisplayHandler_displayAnnotation {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t hkString_strLen(uint64_t);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write16u(uint64_t, uint64_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern void hkOArchive_writeRaw(uint64_t, uint64_t, uint32_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayAnnotation(int64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4, uint32_t argument5)
{
  bool value1;
  uint32_t value2;
  char *value3;
  uint32_t value4;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (uint32_t)hkString_strLen((uint64_t)(argument3));
    value4 = 0xffff;
    if ((int)value2 < 0xffff) {
      value4 = value2;
    }
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value4 + 0xf));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0x14));
    hkOArchive_write16u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(value4 & 0xffff));
    hkOArchive_writeRaw((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint32_t)(value4));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument4));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value3 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayAnnotation

// @f4 0x141a93580
namespace ns_hkServerDebugDisplayHandler_displayBone {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern void hkOArchive_writeArrayFloat32(uint64_t, uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeQuadVector4(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayBone(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5,uint32_t argument6,uint32_t argument7)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(0x31));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0x1e));
    hkDisplaySerializeOStream_writeQuadVector4((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3));
    hkDisplaySerializeOStream_writeQuadVector4((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    hkOArchive_writeArrayFloat32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument5), (uint64_t)(4));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument7));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayBone

// @f4 0x141a93660
namespace ns_hkServerDebugDisplayHandler_displayGeometry_hkArrayBase_hkDisplayGeometry_hkTransformf_u_int_int_int {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkDisplaySerializeOStream_writeTransform(uint64_t, uint64_t);
extern void hkServerDebugDisplayHandler_sendGeometryData(uint64_t, uint64_t);
extern uint64_t getGeometryByteSize(uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayGeometry_hkArrayBase_hkDisplayGeometry_hkTransformf_u_int_int_int(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint64_t argument4, uint32_t argument5,int argument6,uint32_t argument7)
{
  bool value1;
  int value2;
  char *value3;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (int)getGeometryByteSize((uint64_t)(argument3));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value2 + 0x2d));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(5));
    hkServerDebugDisplayHandler_sendGeometryData((uint64_t)(argument1 + -0x40), (uint64_t)(argument3));
    hkDisplaySerializeOStream_writeTransform((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument4));
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument5));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument6));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument7));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value3 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayGeometry_hkArrayBase_hkDisplayGeometry_hkTransformf_u_int_int_int

// @f4 0x141a93750
namespace ns_hkServerDebugDisplayHandler_displayGeometry_hkArrayBase_hkDisplayGeometry_u_int_int_int {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_write64u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);
extern void hkServerDebugDisplayHandler_sendGeometryData(uint64_t, uint64_t);
extern uint64_t getGeometryByteSize(uint64_t);

uint32_t * hkServerDebugDisplayHandler_displayGeometry_hkArrayBase_hkDisplayGeometry_u_int_int_int(int64_t argument1,uint32_t *argument2,uint64_t argument3,uint32_t argument4, int argument5,uint32_t argument6)
{
  bool value1;
  int value2;
  char *value3;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (int)getGeometryByteSize((uint64_t)(argument3));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(value2 + 0x11));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(6));
    hkServerDebugDisplayHandler_sendGeometryData((uint64_t)(argument1 + -0x40), (uint64_t)(argument3));
    hkOArchive_write32u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument4));
    hkOArchive_write64u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)((int64_t)argument5));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument6));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value3 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value3 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace ns_hkServerDebugDisplayHandler_displayGeometry_hkArrayBase_hkDisplayGeometry_u_int_int_int

// @f4 0x141a93830
namespace ns_hkServerDebugDisplayHandler_sendMemStatsDump {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkOArchive_write32u(uint64_t, uint32_t);
extern void hkOArchive_writeRaw(uint64_t, uint64_t, uint32_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_sendMemStatsDump(int64_t argument1,uint32_t *argument2,uint64_t argument3,int argument4)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint32_t)(argument4 + 5));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0xf));
    hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint32_t)(argument4));
    hkOArchive_writeRaw((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint64_t)(argument3), (uint32_t)(argument4));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace ns_hkServerDebugDisplayHandler_sendMemStatsDump

// @f4 0x141a938f0
namespace ns_hkServerDebugDisplayHandler_holdImmediate {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write8u(uint64_t, uint8_t);
extern void hkOArchive_write32u(uint64_t, uint64_t);
extern uint64_t hkOArchive_isOk(uint64_t, uint64_t);

uint32_t * hkServerDebugDisplayHandler_holdImmediate(int64_t argument1,uint32_t *argument2)
{
  bool value1;
  char *value2;
  uint8_t buffer8 [8];

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    hkOArchive_write32u((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(1));
    hkOArchive_write8u((uint64_t)(*(uint64_t *)(argument1 + -0x18)), (uint8_t)(0xb));
  }
  if (*(int64_t *)(argument1 + -0x18) != 0) {
    value2 = (char *)hkOArchive_isOk((uint64_t)(*(int64_t *)(argument1 + -0x18)), (uint64_t)(buffer8));
    if (*value2 != '\0') {
      value1 = true;
      goto finish;
    }
  }
  value1 = false;
finish:
  LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 8)));
  *argument2 = (uint32_t)!value1;
  return argument2;
}
}   // namespace ns_hkServerDebugDisplayHandler_holdImmediate

// @f4 0x141a93980
namespace ns_hkServerDebugDisplayHandler_getConsumableCommands {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char serverDebugDisplayHandler_cmds[];

void* hkServerDebugDisplayHandler_getConsumableCommands(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = serverDebugDisplayHandler_cmds;
    apArg3->m0 = 3;
    return serverDebugDisplayHandler_cmds;
}
}   // namespace ns_hkServerDebugDisplayHandler_getConsumableCommands

// @f4 0x141a93a90
namespace ns_hkServerDebugDisplayHandler_step {
class hkProcess {
public:
    virtual ~hkProcess();
    virtual void step(float frameTimeInMs);
};

class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess {
public:
    virtual void step(float frameTimeInMs);
protected:
    void buildAndSendGeometries();
};

// src: PC_PDB_2019 0x141a93a90
void hkServerDebugDisplayHandler::step(float frameTimeInMs) {
    (void)frameTimeInMs;
    buildAndSendGeometries();
}
}   // namespace ns_hkServerDebugDisplayHandler_step

// @f4 0x141a93aa0
namespace ns_hkServerDebugDisplayHandler_sendGeometryData {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern void hkOArchive_write32(uint64_t, uint32_t);
extern void hkDisplaySerializeOStream_writeDisplayGeometry(uint64_t, uint64_t);

void hkServerDebugDisplayHandler_sendGeometryData(int64_t argument1,int64_t *argument2)
{
  int value1;
  int64_t value2;

  EnterCriticalSection((void *)(*(uint64_t *)(argument1 + 0x48)));
  hkOArchive_write32((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint32_t)((int)argument2[1]));
  value1 = 0;
  if (0 < (int)argument2[1]) {
    value2 = 0;
    do {
      hkDisplaySerializeOStream_writeDisplayGeometry((uint64_t)(*(uint64_t *)(argument1 + 0x28)), (uint64_t)(*(uint64_t *)(*argument2 + value2)));
      value1 = value1 + 1;
      value2 = value2 + 8;
    } while (value1 < (int)argument2[1]);
  }
                     LeaveCriticalSection((void *)(*(uint64_t *)(argument1 + 0x48)));
  return;
}
}   // namespace ns_hkServerDebugDisplayHandler_sendGeometryData

// @f4 0x141a93b20
namespace ns_hkServerDebugDisplayHandler_addGeometryLazily {
struct hkResult { hkResult() {} int m_enum; };
class hkReferencedObject { public: virtual ~hkReferencedObject(); uint32_t m_memSizeAndRefCount; uint32_t m_pad0c; };
class hkProcess {
public:
    virtual ~hkProcess();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
class hkDisplayGeometryBuilder;
class hkTransformf;
class hkDebugDisplayHandler {
public:
    virtual ~hkDebugDisplayHandler();
    virtual hkResult addGeometryLazily(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
};
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler {
public:
    virtual hkResult addGeometryLazily(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
protected:
    hkResult addGeometryInParts(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint);
public:
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    int m_partsMode;   // 88
};

// src: PC_PDB_2019 0x141a93b20
hkResult hkServerDebugDisplayHandler::addGeometryLazily(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkTransformf& transform, unsigned __int64 id, int tag, unsigned __int64 shapeIdHint) {
    hkResult res;
    if (m_partsMode)
        res = addGeometryInParts(source, builder, transform, id, tag, shapeIdHint);
    else
        res = hkDebugDisplayHandler::addGeometryLazily(source, builder, transform, id, tag, shapeIdHint);
    return res;
}
}   // namespace ns_hkServerDebugDisplayHandler_addGeometryLazily

// @f4 0x141a93b90
namespace ns_hkServerDebugDisplayHandler_doesSupportHashes {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50; // +0x50
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkServerDebugDisplayHandler_doesSupportHashes(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m50;
    return apArg2;
}
}   // namespace ns_hkServerDebugDisplayHandler_doesSupportHashes

// @f4 0x141a93ba0
namespace ns_hkServerDebugDisplayHandler_addGeometryHash {
// Windows critical section (the kit has no windows.h)
struct _RTL_CRITICAL_SECTION
{
	void* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

// Havok 2014.1 hkCriticalSection.h, hkWin32CriticalSection.inl
class hkCriticalSection
{
public:
	inline void enter()
	{
		EnterCriticalSection(&m_section);
	}
	inline void leave()
	{
		LeaveCriticalSection(&m_section);
	}

protected:
	_RTL_CRITICAL_SECTION m_section;
};

// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
	hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
public:
	void writeTransform(const hkTransformf& t);
	void writeHash(const hkUint64& hash);
	void writeAabb(const hkAabb& aabb);
};

// hkOArchive::write8u, write32, write32u, write64u (not bound in the shared map)
void hkOArchive_write8u(hkOArchive* ar, hkUint8 v);
void hkOArchive_write32(hkOArchive* ar, hkInt32 v);
void hkOArchive_write32u(hkOArchive* ar, hkUint32 v);
void hkOArchive_write64u(hkOArchive* ar, hkUint64 v);

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

class hkProcess
{
public:
	virtual ~hkProcess();
	virtual int getProcessTag() = 0;

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

// Havok 2014.1 hkDisplayGeometryBuilder.h
class hkDisplayGeometryBuilder : public hkReferencedObject
{
};

// Havok 2014.1 hkDebugDisplayHandler.h
class hkDebugDisplayHandler
{
public:
	typedef hkUint64 Hash;
	virtual ~hkDebugDisplayHandler();
	// color is hkColor::Argb (hkUint32)
	virtual hkResult addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const Hash& hash, const hkAabb& aabb, hkUint32 color, const hkTransformf& transform, hkUlong id, int tag) { return HK_FAILURE; }
};

// Havok 2014.1 hkServerDebugDisplayHandler.h
class hkServerDebugDisplayHandler : public hkReferencedObject, public hkProcess, public hkDebugDisplayHandler
{
public:
	virtual int getProcessTag();
	virtual hkResult addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const Hash& hash, const hkAabb& aabb, hkUint32 color, const hkTransformf& transform, hkUlong id, int tag);

protected:
	mutable hkCriticalSection* m_outstreamLock;

	struct UnbuiltGeometryInfo
	{
		Hash m_hash;
		const hkReferencedObject* m_source;
		hkDisplayGeometryBuilder* m_builder;
	};

	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingRequests;
	hkArray<UnbuiltGeometryInfo> m_geometriesAwaitingDeparture;
	hkReferencedObject* m_continueData;

	typedef hkPointerMap<Hash, int> HashCountMap;
	HashCountMap m_hashCountMap;
};

// src: PC_PDB_2019 0x141a93ba0
hkResult hkServerDebugDisplayHandler::addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const Hash& hash, const hkAabb& aabb, hkUint32 color, const hkTransformf& transform, hkUlong id, int tag)
{
	m_outstreamLock->enter();
	if (m_outStream)
	{
		const int packetSize = 1 + 8 + 6 * 4 + 4 + 7 * 4 + 8 + 4;
		hkOArchive_write32(m_outStream, packetSize);
		hkOArchive_write8u(m_outStream, 0x1b); // hkVisualDebuggerProtocol::HK_ADD_GEOMETRY_HASH
		m_outStream->writeHash(hash);
		m_outStream->writeAabb(aabb);
		hkOArchive_write32u(m_outStream, color);
		m_outStream->writeTransform(transform);
		hkOArchive_write64u(m_outStream, id);
		hkOArchive_write32(m_outStream, tag);
	}
	hkBool streamOK = (m_outStream && m_outStream->isOk());
	m_outstreamLock->leave();

	HashCountMap::Iterator it = m_hashCountMap.findOrInsertKey(hash, 0);
	int count = m_hashCountMap.getValue(it);
	if (count == 0)
	{
		UnbuiltGeometryInfo& info = m_geometriesAwaitingRequests.expandOne();
		info.m_hash = hash;
		info.m_source = source;
		info.m_builder = builder;
		source->addReference();
		builder->addReference();
	}
	m_hashCountMap.setValue(it, count + 1);

	return streamOK ? HK_SUCCESS : HK_FAILURE;
}
}   // namespace ns_hkServerDebugDisplayHandler_addGeometryHash

// @f4 0x141a93d80
namespace ns_hkServerDebugDisplayHandler_addGeometryPart {
// Stand-ins for the Havok visualization types used by this unit.
class hkDisplayGeometry;

template <class T>
class hkArrayBase;

class hkBool {
public:
    hkBool() : m_bool(0) {}
    char m_bool;
};

enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult() : m_enum(HK_SUCCESS) {}
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};

struct hkVector4f {
    float m[4];
};
struct hkRotationf {
    hkVector4f m_col[3];
};
class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct CRITICAL_SECTION_STANDIN {
    void* data[5];
};

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_STANDIN*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_STANDIN*);
}

class hkOArchive {
public:
    hkBool isOk() const;
};

class hkDisplaySerializeOStream : public hkOArchive {
public:
    void writeTransform(hkTransformf const& transform);
};

extern "C" void hkOArchive_write8u(hkOArchive* archive, unsigned char value);
extern "C" void hkOArchive_write32(hkOArchive* archive, unsigned int value);
extern "C" void hkOArchive_write64u(hkOArchive* archive, unsigned __int64 value);
extern "C" unsigned __int64 getGeometryByteSize(hkArrayBase<hkDisplayGeometry*> const& geometries);

class hkServerDebugDisplayHandler {
public:
    char m_padding0[0x28];                       // +0x00..+0x27
    hkDisplaySerializeOStream* m_outstream;      // +0x28
    char m_padding1[0x18];                       // +0x30..+0x47
    CRITICAL_SECTION_STANDIN* m_outstreamLock;   // +0x48

protected:
    void sendGeometryData(hkArrayBase<hkDisplayGeometry*> const& geometries);

    // src: PC_PDB_2019 0x141a93d80
    hkResult addGeometryPart(hkArrayBase<hkDisplayGeometry*> const& geometries,
                             hkTransformf const& transform,
                             unsigned __int64 id,
                             int tag,
                             unsigned __int64 shapeIdHint,
                             hkBool final);
};

hkResult hkServerDebugDisplayHandler::addGeometryPart(hkArrayBase<hkDisplayGeometry*> const& geometries,
                                                     hkTransformf const& transform,
                                                     unsigned __int64 id,
                                                     int tag,
                                                     unsigned __int64 shapeIdHint,
                                                     hkBool final)
{
    EnterCriticalSection(m_outstreamLock);

    if (m_outstream)
    {
        if (final.m_bool)
        {
            hkOArchive_write32(m_outstream, static_cast<unsigned int>(getGeometryByteSize(geometries) + 0x29));
            hkOArchive_write8u(m_outstream, 0x1a);
            sendGeometryData(geometries);
            m_outstream->writeTransform(transform);
            hkOArchive_write64u(m_outstream, id);
            hkOArchive_write32(m_outstream, static_cast<unsigned int>(tag));
        }
        else
        {
            hkOArchive_write32(m_outstream, static_cast<unsigned int>(getGeometryByteSize(geometries) + 1));
            hkOArchive_write8u(m_outstream, 0x19);
            sendGeometryData(geometries);
        }
    }

    bool ok = (m_outstream != 0) && (m_outstream->isOk().m_bool != 0);

    LeaveCriticalSection(m_outstreamLock);

    return hkResult(ok ? HK_SUCCESS : HK_FAILURE);
}
}   // namespace ns_hkServerDebugDisplayHandler_addGeometryPart
