// Functions of Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcba90
namespace ns_hkbEventsFromRangeModifier_createInternalState {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};
template <typename T>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkBaseObject { public: virtual ~hkBaseObject() {} };
class hkReferencedObject : public hkBaseObject {
public:
    static void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    static void operator delete(void* p, size_t nbytes);
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    uint32_t m_memSizeAndRefCount;   // 08
};
class hkbEventsFromRangeModifierInternalState : public hkReferencedObject {
public:
    hkbEventsFromRangeModifierInternalState() {}
    virtual ~hkbEventsFromRangeModifierInternalState();
    hkArray<bool> m_wasActiveInPreviousFrame;   // 10
};
class hkbEventsFromRangeModifier : public hkReferencedObject {
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcba90
hkReferencedObject* hkbEventsFromRangeModifier::createInternalState() {
    return new hkbEventsFromRangeModifierInternalState();
}
}   // namespace ns_hkbEventsFromRangeModifier_createInternalState

// @f4 0x141fcbaf0
namespace ns_hkbEventsFromRangeModifier_getInternalState {
class hkbEventsFromRangeModifierInternalState : public hkReferencedObject {
public:
    hkArray<hkBool> m_wasActive;
};
class hkbEventsFromRangeModifier : public hkReferencedObject {
public:
    char pad[0x68 - sizeof(hkReferencedObject)];
    hkArray<hkBool> m_wasActive;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
};

// src: PC_PDB_2019 0x141fcbaf0
void hkbEventsFromRangeModifier::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbEventsFromRangeModifierInternalState& state = static_cast<hkbEventsFromRangeModifierInternalState&>(internalStateOut);
    state.m_wasActive = m_wasActive;
}
}   // namespace ns_hkbEventsFromRangeModifier_getInternalState

// @f4 0x141fcbba0
namespace ns_hkbEventsFromRangeModifier_setInternalState {
// src: PC_PDB_2019 0x141fcbba0
struct Allocator
{
    struct VTable
    {
        void* slots[3];
        void* (*bufAlloc)(Allocator* self, int& reqNumBytesInOut);   // +0x18
        void (*bufFree)(Allocator* self, void* p, int numBytes);      // +0x20
    };
    VTable* vtbl;
};
extern Allocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

struct hkBool { char m_bool; };

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }
    __forceinline hkArray& operator=(const hkArray& a)
    {
        if (getCapacity() < a.m_size)
        {
            if (m_capacityAndFlags >= 0)
                hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, getCapacity() * sizeof(T));
            int numBytes = a.m_size * sizeof(T);
            m_data = (T*)hkContainerHeapAllocator_s_alloc.vtbl->bufAlloc(&hkContainerHeapAllocator_s_alloc, numBytes);
            m_capacityAndFlags = numBytes / sizeof(T);
        }
        int n = a.m_size;
        m_size = n;
        copy(m_data, a.m_data, n);
        return *this;
    }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
};

class hkbEventsFromRangeModifierInternalState : public hkReferencedObject
{
public:
    hkArray<hkBool> m_wasActiveInPreviousFrame; // +0x10
};

class hkbModifier : public hkReferencedObject
{
public:
    char pad10[0x58];
};

class hkbEventsFromRangeModifier : public hkbModifier
{
public:
    virtual void setInternalState(const hkReferencedObject& internalStateIn);
    hkArray<hkBool> m_wasActiveInPreviousFrame; // +0x68
};

void hkbEventsFromRangeModifier::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbEventsFromRangeModifierInternalState& internalState = (const hkbEventsFromRangeModifierInternalState&)internalStateIn;
    m_wasActiveInPreviousFrame = internalState.m_wasActiveInPreviousFrame;
}
}   // namespace ns_hkbEventsFromRangeModifier_setInternalState

// @f4 0x141fcbc70
namespace ns_hkbEventsFromRangeModifierInternalState_operator_new {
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

void hkbEventsFromRangeModifierInternalState_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbEventsFromRangeModifierInternalState_operator_new
