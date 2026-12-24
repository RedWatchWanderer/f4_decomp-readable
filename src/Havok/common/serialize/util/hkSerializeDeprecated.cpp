// Functions of Havok/common/serialize/util/hkSerializeDeprecated in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <new>
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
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
extern uint8_t str_XML_packfile_support_is_not_linked_Perha;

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
        hkStringPtr_operator_assign_char(state + 1, &str_XML_packfile_support_is_not_linked_Perha);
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

// @f4 0x1417fb040
namespace ns_hkSerializeDeprecated_operator_delete {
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

void hkSerializeDeprecated_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkSerializeDeprecated_operator_delete

// @f4 0x1417fb090
namespace ns_hkSerializeDeprecated_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkSerializeDeprecated_scalar_deleting_dtor

// @f4 0x142ae1e80
namespace ns_init_hkSingletonRegisterhkSerializeDeprecated {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkSerializeDeprecated_m_next;
    extern float hkSingletonRegisterhkSerializeDeprecated;
}

void init_hkSingletonRegisterhkSerializeDeprecated() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkSerializeDeprecated_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkSerializeDeprecated;
}
}   // namespace ns_init_hkSingletonRegisterhkSerializeDeprecated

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
