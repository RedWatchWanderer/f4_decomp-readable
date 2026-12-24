// Functions of Havok/common/serialize/util/hkSerializeDeprecated in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1417fad50
namespace ns_hkSerializeDeprecated_isEnabled {
// src: PC_PDB_2019 (hkSerializeDeprecated), 16 bytes
class hkSerializeDeprecated {
public:
    virtual bool isEnabled() const;
};

// Deprecated serialization is off.
// src: PC_PDB_2019 0x1417fad50
bool hkSerializeDeprecated::isEnabled() const
{
    return false;
}
}   // namespace ns_hkSerializeDeprecated_isEnabled

// @f4 0x1417fad60
namespace ns_hkSerializeDeprecated_saveXmlPackfile {
extern uint8_t string_1505;

void hkStringPtr_operator_assign_char(void* context, uint8_t* data);

struct State
{
    uint32_t status;
    uint32_t unk04;
};

uint32_t* hkSerializeDeprecated_saveXmlPackfile(void* unused1, uint32_t* result, void* unused3,
                        void* unused4, void* unused5, void* unused6,
                        void* unused7, State* state)
{
    if (state != 0 && state->status == 0)
    {
        state->status = 7;
        hkStringPtr_operator_assign_char(state + 1, &string_1505);
        *result = 1;
        return result;
    }
    *result = 1;
    return result;
}
}   // namespace ns_hkSerializeDeprecated_saveXmlPackfile

// @f4 0x1417fadc0
namespace ns_hkSerializeDeprecated_isLoadable {
namespace hkSerializeUtil {
struct FormatDetails {
    uint8_t m_data[40];
};
}

// src: PC_PDB_2019 (hkSerializeDeprecated), 16 bytes
class hkSerializeDeprecated {
public:
    virtual unsigned int isLoadable(const hkSerializeUtil::FormatDetails& details);
};

// Nothing in the deprecated format is loadable.
// src: PC_PDB_2019 0x1417fadc0
unsigned int hkSerializeDeprecated::isLoadable(const hkSerializeUtil::FormatDetails& details)
{
    return 0;
}
}   // namespace ns_hkSerializeDeprecated_isLoadable

// @f4 0x1417fadd0
namespace ns_hkSerializeDeprecated_loadOldPackfile {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

extern unsigned char missingFeatureError[];
void hkStringPtr_operator_assign_char(void*, void*, void*, Object*);

int hkSerializeDeprecated_loadOldPackfile(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    if (apArg4 != 0)
    {
        if (apArg4->m0 == 0)
        {
            apArg4->m0 = 7;
            hkStringPtr_operator_assign_char(&apArg4->m8, missingFeatureError, apArg3, apArg4);
        }
    }
    return 0;
}
}   // namespace ns_hkSerializeDeprecated_loadOldPackfile

// @f4 0x1417fae10
namespace ns_hkSerializeDeprecated_loadOldPackfileOnHeap {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

extern unsigned char missingFeatureError[];
void hkStringPtr_operator_assign_char(void*, void*, void*, Object*);

int hkSerializeDeprecated_loadOldPackfileOnHeap(void* apArg1, void* apArg2, void* apArg3, Object* apArg4)
{
    if (apArg4 != 0)
    {
        if (apArg4->m0 == 0)
        {
            apArg4->m0 = 7;
            hkStringPtr_operator_assign_char(&apArg4->m8, missingFeatureError, apArg3, apArg4);
        }
    }
    return 0;
}
}   // namespace ns_hkSerializeDeprecated_loadOldPackfileOnHeap

// @f4 0x1417faf80
namespace ns_createInstance {
// src: PC_PDB_2019 0x1417faf80

// The deprecated-serializer singleton is not part of the shared headers, so the pieces this
// accessor needs are declared here.

// The serializer interface. Its use counter and the flag that says the counter is maintained
// atomically share one word at 0x08: the count in the low half, the flag in the high half.
class hkSerializeDeprecated
{
public:
    hkSerializeDeprecated()
        : m_refCountAndFlags(0xffff0001)
    {
    }

    virtual ~hkSerializeDeprecated();
    virtual void unused();

    union
    {
        long m_refCountAndFlags;              // 0x08
        struct
        {
            unsigned short m_refCount;
            unsigned short m_flags;
        };
    };
};

// The singleton object, the guard that says it has been constructed, and its destructor.
extern hkSerializeDeprecated s_instance_hkSerializeDeprecated;
extern unsigned int S1_hkSerializeDeprecated;
void atexit_createInstance_s_instance();

// Hands out the one serializer object, constructing it on first use and counting the use.
hkSerializeDeprecated* createInstance()
{
    if (!(S1_hkSerializeDeprecated & 1))
    {
        S1_hkSerializeDeprecated |= 1;
        new (&s_instance_hkSerializeDeprecated) hkSerializeDeprecated;
        atexit(atexit_createInstance_s_instance);
    }
    if (s_instance_hkSerializeDeprecated.m_flags)
    {
        long old;
        do
        {
            old = s_instance_hkSerializeDeprecated.m_refCountAndFlags;
        } while (_InterlockedCompareExchange(&s_instance_hkSerializeDeprecated.m_refCountAndFlags,
                                              (((old + 1) ^ old) & 0xffff) ^ old, old) != old);
    }
    return &s_instance_hkSerializeDeprecated;
}
}   // namespace ns_createInstance

// @f4 0x142bfcaa0
namespace ns_atexit_createInstance_s_instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* s_instance_hkSerializeDeprecated;

void atexit_createInstance_s_instance()
{
    s_instance_hkSerializeDeprecated = &hkBaseObject_vftable;
}
}   // namespace ns_atexit_createInstance_s_instance
