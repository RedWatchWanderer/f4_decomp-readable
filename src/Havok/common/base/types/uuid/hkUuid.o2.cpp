// Functions of Havok/common/base/types/uuid/hkUuid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x141ef6e90
namespace ns_hkUuid_ctor_u_int_u_int_u_int_u_int {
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
}   // namespace ns_hkUuid_ctor_u_int_u_int_u_int_u_int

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
