// Functions of shared/havok/HavokStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140634720
namespace ns_HavokError_dtor {
// src: PC_PDB_2019 0x140634720
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator s_alloc;
};
struct Allocator
{
    struct VTable
    {
        void* slots[4];
        void (*bufFree)(Allocator* self, void* p, int numBytes); // +0x20
    };
    VTable* vtbl;
};
extern Allocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

template <class T, class Alloc>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

template <class K> struct hkMapOperations {};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    void clearAndDeallocate(Allocator& alloc) { clearAndDeallocate((hkMemoryAllocator&)alloc); }
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    unsigned short m_memSizeAndFlags;
    unsigned short m_referenceCount;
};

class hkError : public hkReferencedObject
{
public:
    virtual ~hkError() {}
};

class HavokError : public hkError
{
public:
    struct hkFileLine { const char* file; int line; };
    virtual ~HavokError();
protected:
    void KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& a);
public:
    hkArray<hkFileLine, hkContainerHeapAllocator> m_array;
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_map;
};

HavokError::~HavokError()
{
    KillArray(m_array);
    m_map.clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace ns_HavokError_dtor

// @f4 0x1429d94e0
namespace ns_init_bDisableHavokAsserts {
// src: PC_PDB_2019 0x1429d94e0: bDisableHavokAsserts. One definition, two functions: its dynamic initializer 0x1429d94e0 and its atexit
// destructor 0x142b70310.
SettingT<INISettingCollection> bDisableHavokAsserts("bDisableHavokAsserts:HAVOK", false);
}   // namespace ns_init_bDisableHavokAsserts

// @f4 0x142b70310
namespace ns_atexit_bDisableHavokAsserts {
// src: PC_PDB_2019 0x1429d94e0: bDisableHavokAsserts. One definition, two functions: its dynamic initializer 0x1429d94e0 and its atexit
// destructor 0x142b70310.
SettingT<INISettingCollection> bDisableHavokAsserts("bDisableHavokAsserts:HAVOK", false);
}   // namespace ns_atexit_bDisableHavokAsserts
