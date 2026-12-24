// Functions of Havok/common/serialize/serialize/platform/hkPlatformObjectWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141934e50
namespace ns_hkPlatformObjectWriter_Cache_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

template <class T, class A>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            A::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class K>
struct hkMapOperations
{
};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <class K, class V, class A>
class hkPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
public:
    ~hkPointerMap() { clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }
};

struct hkResult { hkResult(int e) : m_enum(e) {} int m_enum; };
namespace hkDeepCopier
{
    hkResult freeDeepCopy(void* p);
}

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hkClass;

class hkPlatformObjectWriter
{
public:
    class Cache : public hkReferencedObject
    {
    public:
        virtual ~Cache();

        hkPointerMap<const void*, void*, hkContainerHeapAllocator> m_platformClassFromHostClass;
        hkPointerMap<const hkClass*, int, hkContainerHeapAllocator> m_platformClassComputed;
        hkArray<void*, hkContainerHeapAllocator> m_allocations;
    };
};

// src: PC_PDB_2019 0x141934e50
hkPlatformObjectWriter::Cache::~Cache()
{
    for (int i = 0; i < m_allocations.m_size; ++i)
        hkDeepCopier::freeDeepCopy(m_allocations.m_data[i]);
}
}   // namespace ns_hkPlatformObjectWriter_Cache_dtor
