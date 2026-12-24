// Functions of Havok/common/base/types/uuid/hkUuid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <time.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141ef6e90
namespace ns_hkUuid_ctor_uint {
// src: PC_PDB_2019 0x141ef6e90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct unsigned_int_16B
{
    unsigned_int_16B(uint32_t aunk00, uint32_t aunk04, uint32_t aunk08, uint32_t aunk0C) : unk00(aunk00), unk04(aunk04), unk08(aunk08), unk0C(aunk0C) {}

    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkUuid
{
public:
    hkUuid(unsigned int, unsigned int, unsigned int, unsigned int);

    unsigned_int_16B m_data;   // 00 unsigned int[16B]
};

hkUuid::hkUuid(unsigned int d0, unsigned int d1, unsigned int d2, unsigned int d3)
    : m_data((uint32_t)d0, (uint32_t)d1, (uint32_t)d2, (uint32_t)d3)
{
}
}   // namespace ns_hkUuid_ctor_uint

// @f4 0x141ef6eb0
namespace ns_hkUuid_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ef6eb0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkUuid {
public:
    hkUuid(class hkFinishLoadedObjectFlag);
};

hkUuid::hkUuid(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkUuid_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ef6ec0
namespace ns_hkUuid_getNil {
extern unsigned char s_nilUuid[];

void* hkUuid_getNil()
{
    return s_nilUuid;
}
}   // namespace ns_hkUuid_getNil

// @f4 0x141ef6ed0
namespace ns_hkUuid_isValidUuidString {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x4];
    unsigned char md; // +0xd
    uint8_t pade[0x4];
    unsigned char m12; // +0x12
    uint8_t pad13[0x4];
    unsigned char m17; // +0x17
};

int hkString_strLen(void*);
extern "C" __declspec(dllimport) int __stdcall isxdigit(int);

bool hkUuid_isValidUuidString(Object* apArg1)
{
    if (hkString_strLen(apArg1) != 0x24)
    {
        return false;
    }
    __int64 cur = 0;
    do
    {
        if ((isxdigit(((signed char*)apArg1)[cur])) == 0)
        {
            return false;
        }
        cur = cur + 1;
    } while ((cur) <= 7);
    __int64 value8 = cur;
    if (apArg1->m8 == 0x2d)
    {
        __int64 cur2 = 9;
        do
        {
            if ((isxdigit(((signed char*)apArg1)[cur2])) == 0)
            {
                return false;
            }
            cur2 = cur2 + 1;
        } while ((cur2) <= 0xc);
        __int64 value7 = cur2;
        if (apArg1->md == 0x2d)
        {
            __int64 cur3 = 0xe;
            do
            {
                if ((isxdigit(((signed char*)apArg1)[cur3])) == 0)
                {
                    return false;
                }
                cur3 = cur3 + 1;
            } while ((cur3) <= 0x11);
            __int64 value6 = cur3;
            if (apArg1->m12 == 0x2d)
            {
                __int64 cur4 = 0x13;
                do
                {
                    if ((isxdigit(((signed char*)apArg1)[cur4])) == 0)
                    {
                        return false;
                    }
                    cur4 = cur4 + 1;
                } while ((cur4) <= 0x16);
                if (apArg1->m17 == 0x2d)
                {
                    __int64 cur5 = 0x18;
                    do
                    {
                        if ((isxdigit(((signed char*)apArg1)[cur5])) == 0)
                        {
                            return false;
                        }
                        cur5 = cur5 + 1;
                    } while ((cur5) <= 0x23);
                    return true;
                }
                value6 = cur4;
            }
            value7 = value6;
        }
        value8 = value7;
    }
    return false;
}
}   // namespace ns_hkUuid_isValidUuidString

// @f4 0x141ef6fd0
namespace ns_hkUuid_setRandom {
// Havok 2014.1 hkMT19937RandomGenerator.h
class hkMT19937RandomGenerator
{
public:
	hkUint32 getRand();

protected:
	hkUint16 m_index;
	hkUint32* m_state;
};

class hkUuidPseudoRandomGenerator : public hkReferencedObject, public hkSingleton<hkUuidPseudoRandomGenerator>
{
public:
	hkMT19937RandomGenerator m_generator;
};

extern hkUuidPseudoRandomGenerator* hkSingleton_hkUuidPseudoRandomGenerator_s_instance;   // hkSingleton<hkUuidPseudoRandomGenerator>::s_instance (static member name not in the symbol map)

// Havok 2014.1 hkUuid.h
class hkUuid
{
public:
	void setRandom();

protected:
	hkUint32 m_data[4];
};

// RFC-4122 field view of the 128 bits
struct hkUuidFields
{
	hkUint32 m_timeLow;
	hkUint16 m_timeMid;
	hkUint16 m_timeHiAndVersion;
	hkUint8 m_node[8];
};
union hkUuidView
{
	hkUint64 m_quad[2];
	hkUuidFields m_fields;
};

// src: PC_PDB_2019 0x141ef6fd0
void hkUuid::setRandom()
{
	hkReferencedObject::lockAll();
	hkUint32 r0 = hkSingleton_hkUuidPseudoRandomGenerator_s_instance->m_generator.getRand();
	hkUint32 r1 = hkSingleton_hkUuidPseudoRandomGenerator_s_instance->m_generator.getRand();
	hkUint32 r2 = hkSingleton_hkUuidPseudoRandomGenerator_s_instance->m_generator.getRand();
	hkUint32 r3 = hkSingleton_hkUuidPseudoRandomGenerator_s_instance->m_generator.getRand();
	hkUuidView r;
	hkUuidFields& f = r.m_fields;
	f.m_timeLow = r0;
	f.m_timeMid = hkUint16(r1 >> 16);
	f.m_timeHiAndVersion = hkUint16(r1);
	f.m_node[0] = hkUint8(r2 >> 24);
	f.m_node[1] = hkUint8(r2 >> 16);
	f.m_node[2] = hkUint8(r2 >> 8);
	f.m_node[3] = hkUint8(r2);
	f.m_node[4] = hkUint8(r3 >> 24);
	f.m_node[5] = hkUint8(r3 >> 16);
	f.m_node[6] = hkUint8(r3 >> 8);
	f.m_node[7] = hkUint8(r3);
	// RFC-4122 variant bits
	f.m_node[0] = (f.m_node[0] & 0x3f) | 0x80;
	// RFC-4122 version 4
	f.m_timeHiAndVersion = (f.m_timeHiAndVersion & 0x0fff) | 0x4000;
	*reinterpret_cast<hkUuidView*>(m_data) = r;
	hkReferencedObject::unlockAll();
}
}   // namespace ns_hkUuid_setRandom

// @f4 0x141ef70e0
namespace ns_hkUuid_setFromString {
extern "C" bool hkUuid_isValidUuidString(const char* s);
extern "C" int hkString_atoull(const char* text, int radix);
extern "C" int hkString_atoi(const char* text, int radix);

class hkUuid
{
public:
    hkResult* setFromString(hkResult* result, const char* uuidString);
    unsigned char m_data[16];
};

// src: PC_PDB_2019 0x141ef70e0
hkResult* hkUuid::setFromString(hkResult* result, char const* uuidString)
{
    char uuidStringCopy[43];
    uint8_t uuid[16];

    if (!hkUuid_isValidUuidString(uuidString))
    {
        result->m_enum = HK_FAILURE;
        return result;
    }

    for (int i = 0; i < 36; ++i)
        uuidStringCopy[i] = uuidString[i];
    uuidStringCopy[42] = 0;
    uuidStringCopy[39] = 0;
    uuidStringCopy[36] = 0;
    uuidStringCopy[18] = 0;
    uuidStringCopy[13] = 0;
    uuidStringCopy[8] = 0;
    uuidStringCopy[41] = uuidStringCopy[35];
    uuidStringCopy[40] = uuidStringCopy[34];
    uuidStringCopy[38] = uuidStringCopy[33];
    uuidStringCopy[33] = 0;
    uuidStringCopy[37] = uuidStringCopy[32];
    uuidStringCopy[35] = uuidStringCopy[31];
    uuidStringCopy[34] = uuidStringCopy[30];
    uuidStringCopy[30] = 0;
    uuidStringCopy[32] = uuidStringCopy[29];
    uuidStringCopy[31] = uuidStringCopy[28];
    uuidStringCopy[29] = uuidStringCopy[27];
    uuidStringCopy[27] = 0;
    uuidStringCopy[28] = uuidStringCopy[26];
    uuidStringCopy[26] = uuidStringCopy[25];
    uuidStringCopy[25] = uuidStringCopy[24];
    uuidStringCopy[24] = 0;
    uuidStringCopy[23] = uuidStringCopy[22];
    uuidStringCopy[22] = uuidStringCopy[21];
    uuidStringCopy[21] = 0;

    *(uint32_t*)uuid = (uint32_t)hkString_atoull(uuidStringCopy, 16);
    *(uint16_t*)(uuid + 4) = (uint16_t)hkString_atoi(uuidStringCopy + 9, 16);
    *(uint16_t*)(uuid + 6) = (uint16_t)hkString_atoi(uuidStringCopy + 14, 16);
    uuid[8] = (uint8_t)hkString_atoi(uuidStringCopy + 19, 16);
    uuid[9] = (uint8_t)hkString_atoi(uuidStringCopy + 22, 16);
    uuid[10] = (uint8_t)hkString_atoi(uuidStringCopy + 25, 16);
    uuid[11] = (uint8_t)hkString_atoi(uuidStringCopy + 28, 16);
    uuid[12] = (uint8_t)hkString_atoi(uuidStringCopy + 31, 16);
    uuid[13] = (uint8_t)hkString_atoi(uuidStringCopy + 34, 16);
    uuid[14] = (uint8_t)hkString_atoi(uuidStringCopy + 37, 16);
    uuid[15] = (uint8_t)hkString_atoi(uuidStringCopy + 40, 16);

    result->m_enum = HK_SUCCESS;
    memcpy(m_data, uuid, 16);
    return result;
}
}   // namespace ns_hkUuid_setFromString

// @f4 0x141ef72c0
namespace ns_hkUuid_setCombination {
// Havok 2014.1 hkUuid.h
class hkUuid
{
public:
	void setCombination(const hkUuid& uuid1, const hkUuid& uuid2);

protected:
	hkUint32 m_data[4];
};

// RFC-4122 field view of the 128 bits
struct hkUuidFields
{
	hkUint32 m_timeLow;
	hkUint16 m_timeMid;
	hkUint16 m_timeHiAndVersion;
	hkUint8 m_node[8];
};
union hkUuidView
{
	hkUint64 m_quad[2];
	hkUuidFields m_fields;
};

// src: PC_PDB_2019 0x141ef72c0
void hkUuid::setCombination(const hkUuid& uuid1, const hkUuid& uuid2)
{
	hkUuidView a = *reinterpret_cast<const hkUuidView*>(uuid1.m_data);
	hkUuidView b = *reinterpret_cast<const hkUuidView*>(uuid2.m_data);
	hkUuidView r;
	const hkUuidFields& fb = b.m_fields;
	const hkUuidFields& fa = a.m_fields;
	hkUuidFields& fr = r.m_fields;
	fr.m_timeLow = fa.m_timeLow ^ fb.m_timeLow;
	fr.m_timeMid = fa.m_timeMid ^ fb.m_timeMid;
	fr.m_timeHiAndVersion = fa.m_timeHiAndVersion ^ fb.m_timeHiAndVersion;
	for (int i = 0; i < 8; i++)
	{
		fr.m_node[i] = fa.m_node[i] ^ fb.m_node[i];
	}
	// RFC-4122 variant bits
	fr.m_node[0] = (fr.m_node[0] & 0x3f) | 0x80;
	// RFC-4122 version 4
	fr.m_timeHiAndVersion = (fr.m_timeHiAndVersion & 0x0fff) | 0x4000;
	*reinterpret_cast<hkUuidView*>(m_data) = r;
}
}   // namespace ns_hkUuid_setCombination

// @f4 0x141ef7390
namespace ns_hkUuid_setCombination_char {
// src: PC_PDB_2019 0x141ef7390
struct hkUuid {
  unsigned long long m_lo;
  unsigned long long m_hi;
  void setCombination(const hkUuid& srcUuid, const char* combineString);
};
void hkUuid::setCombination(const hkUuid& srcUuid, const char* combineString)
{
  hkUuid tmp = srcUuid;
  unsigned char* bytes = (unsigned char*)&tmp;
  int i = 0;
  while (*combineString) {
    bytes[10 + i] ^= (unsigned char)*combineString;
    combineString++;
    i = (i + 1) % 6;
  }
  *this = tmp;
}
}   // namespace ns_hkUuid_setCombination_char

// @f4 0x141ef7400
namespace ns_hkUuid_toString {
// src: UUID format string referenced by toString.
extern const char str_8x_4x_4x_2x_2x_2x_2x_2x_2x_2x_2x[];

// src: PC_PDB_2019 0x141ef7400
class hkUuid
{
public:
    const char* toString(hkStringBuf& sbuf) const;

private:
    unsigned int m_data[4];
};

// src: PC_PDB_2019 0x141ef7400
const char* hkUuid::toString(hkStringBuf& sbuf) const
{
    // src: reasoned name for the local copy of the UUID's storage.
    hkUint64 uuid[2];
    // Q14: Copy the storage in two halves before reading the text groups.
    hkMemUtil::memCpyOneAligned<sizeof(uuid), sizeof(hkUint64)>(uuid, m_data);
    // src: reasoned names for the word and byte views of the UUID.
    const uint16_t* words = reinterpret_cast<const uint16_t*>(uuid);
    const uint8_t* bytes = reinterpret_cast<const uint8_t*>(uuid);
    sbuf.printf(str_8x_4x_4x_2x_2x_2x_2x_2x_2x_2x_2x, static_cast<hkUint32>(uuid[0]), words[2], words[3], bytes[8],
                bytes[9], bytes[10], bytes[11], bytes[12], bytes[13], bytes[14], bytes[15]);
    return sbuf.cString();
}
}   // namespace ns_hkUuid_toString

// @f4 0x141ef74d0
namespace ns_hkUuidPseudoRandomGeneratorcreate {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkUuidPseudoRandomGenerator_ctor(uint64_t);

void hkUuidPseudoRandomGeneratorcreate(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  if (value1 == 0) {
    return;
  }
  hkUuidPseudoRandomGenerator_ctor((uint64_t)(value1));
  return;
}
}   // namespace ns_hkUuidPseudoRandomGeneratorcreate

// @f4 0x141ef7560
namespace ns_hkUuidPseudoRandomGenerator_ctor {
extern void* hkUuidPseudoRandomGenerator_vftable;
extern __time64_t (*imp_time64)(__time64_t*);
extern clock_t (*imp_clock)();

void hkMT19937RandomGenerator_ctor(void* state);
void hkMT19937RandomGenerator_initialize(void* state, uint32_t seed);

struct Object
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t state;
};

Object* hkUuidPseudoRandomGenerator_ctor(Object* generator)
{
    void* vtable = &hkUuidPseudoRandomGenerator_vftable;
    generator->unk08 = 0xffff0001;
    generator->vtable = vtable;
    hkMT19937RandomGenerator_ctor(&generator->state);

    __time64_t seconds = imp_time64(0);
    clock_t ticks = imp_clock();
    uint32_t seed = (uint32_t)seconds ^ (uint32_t)ticks;
    hkMT19937RandomGenerator_initialize(&generator->state, seed);

    return generator;
}
}   // namespace ns_hkUuidPseudoRandomGenerator_ctor

// @f4 0x141ef75c0
namespace ns_hkUuidPseudoRandomGenerator_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkMT19937RandomGenerator_dtor(void*);

void* hkUuidPseudoRandomGenerator_dtor(Object* apArg1)
{
    hkMT19937RandomGenerator_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkUuidPseudoRandomGenerator_dtor

// @f4 0x141ef75f0
namespace ns_hkUuidPseudoRandomGenerator_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkUuidPseudoRandomGenerator_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkUuidPseudoRandomGenerator_operator_new

// @f4 0x141ef7620
namespace ns_hkUuidPseudoRandomGenerator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkUuidPseudoRandomGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkUuidPseudoRandomGenerator_operator_delete

// @f4 0x142b14e00
namespace ns_init_hkSingletonRegisterhkUuidPseudoRandomGenerator {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkUuidPseudoRandomGenerator_m_next;
    extern float hkSingletonRegisterhkUuidPseudoRandomGenerator;
}

void init_hkSingletonRegisterhkUuidPseudoRandomGenerator() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkUuidPseudoRandomGenerator_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkUuidPseudoRandomGenerator;
}
}   // namespace ns_init_hkSingletonRegisterhkUuidPseudoRandomGenerator

// @f4 0x142b14e20
namespace ns_init_s_nilUuid {
// Four 32-bit values stored together.  src: reasoned name
struct Quad {
    int32_t first;   // 0x00
    int32_t second;  // 0x04
    int32_t third;   // 0x08
    int32_t fourth;  // 0x0c
};

extern "C" Quad* hkUuid_ctor_uint(Quad* self, int32_t first, int32_t second, int32_t third,
                               int32_t fourth);
extern "C" Quad s_nilUuid;

// Zeroes the shared quad.  src: reasoned name
void ResetQuad()
{
    hkUuid_ctor_uint(&s_nilUuid, 0, 0, 0, 0);
}
}   // namespace ns_init_s_nilUuid
