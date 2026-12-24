// Functions of Havok/behavior/behavior/modifier/attribute/hkbAttributeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141ecc200
namespace ns_hkbAttributeModifier_scalar_deleting_dtor {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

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

class hkContainerHeapAllocator
{
public:
    virtual ~hkContainerHeapAllocator();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);       // 0x20
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocatorRef
{
    static hkContainerHeapAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T>
struct hkArray
{
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocatorRef::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    virtual ~hkbNode();

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
    char pad0c[0x58 - 0xc];
};

struct Assignment
{
    void* data;
};

class __declspec(novtable) hkbAttributeModifier : public hkbNode
{
public:
    void operator delete(void* p, size_t nbytes)
    {
        hkbAttributeModifier* object = static_cast<hkbAttributeModifier*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    void* hkbAttributeModifier_scalar_deleting_dtor(uint32_t flags);

    hkArray<Assignment> m_assignments;  // 0x58
};

void* hkbAttributeModifier::hkbAttributeModifier_scalar_deleting_dtor(uint32_t flags)
{
    this->hkbAttributeModifier::~hkbAttributeModifier();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkbAttributeModifier_scalar_deleting_dtor
