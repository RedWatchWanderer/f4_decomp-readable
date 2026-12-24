// Functions of Havok/behavior/custom/modifier/bstimer/BSTimerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f76120
namespace ns_BSTimerModifier_dtor {
struct hkbNode {
    virtual ~hkbNode();
};

struct RefCountedAlarm {
    virtual ~RefCountedAlarm();
    virtual void firstVirtual();
    virtual void secondVirtual();
    virtual void destroy();

    union {
        volatile long packed;
        struct {
            volatile short refCount;
            short flags;
        } parts;
    };
};

class __declspec(novtable) BSTimerModifier : public hkbNode {
public:
    // src: PC_PDB_2019 0x141f76120
    ~BSTimerModifier();

private:
    char reserved0[0x50];
    float m_alarmTimeSeconds;
    char reserved1[8];
    RefCountedAlarm* m_alarmData;
    char reserved2[0x10];
};

BSTimerModifier::~BSTimerModifier()
{
    RefCountedAlarm* alarm = m_alarmData;
    if (alarm && alarm->parts.flags != 0) {
        long previous, newCount;
        do {
            previous = alarm->packed;
            newCount = static_cast<long>((static_cast<uint32_t>(previous) & 0xffff0000u) |
                                         ((static_cast<uint32_t>(previous) - 1u) & 0xffffu));
        } while (_InterlockedCompareExchange(&alarm->packed, newCount, previous) != previous);
        if (static_cast<short>(newCount) == 0) {
            alarm->destroy();
        }
    }
    m_alarmData = 0;
}
}   // namespace ns_BSTimerModifier_dtor

// @f4 0x141f76200
namespace ns_BSTimerModifier_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class Shared
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct SharedRef
{
    ~SharedRef() throw()
    {
        Shared* s = shared;
        if (s)
            s->Release();
        shared = 0;
    }
    Shared* shared;
};

// Stand-in for the base class (destructor hkbNode_dtor).
class Base_hkbNode_dtor
{
public:
    virtual ~Base_hkbNode_dtor();

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0C[0x68 - 0xC];
};

// src: RTTI (class name)
class BSTimerModifier : public Base_hkbNode_dtor
{
public:
    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        BSTimerModifier* object = static_cast<BSTimerModifier*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* BSTimerModifier_scalar_deleting_dtor(uint32_t flags);

    SharedRef shared;         // 0x68
    char pad70[0x78 - 0x70];
};

void* BSTimerModifier::BSTimerModifier_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTimerModifier::~BSTimerModifier();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_BSTimerModifier_scalar_deleting_dtor
