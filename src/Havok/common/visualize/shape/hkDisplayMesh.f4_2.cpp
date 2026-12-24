// Functions of Havok/common/visualize/shape/hkDisplayMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141aab070
#pragma push_macro("HKBASE")
namespace ns_hkDisplayMesh_dtor {
// src: PC_PDB_2019 0x141aab070
#define HKBASE __declspec(novtable)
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

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkArray()
    {
        for (int i = m_size - 1; i >= 0; i--)
            m_data[i].~T();
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class HKBASE hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class HKBASE hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const; // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class __declspec(novtable) hkDisplayGeometry : public hkReferencedObject
{
public:
    virtual ~hkDisplayGeometry();
    char pad10[0x60];
};

class __declspec(novtable) hkDisplayMesh : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayMesh();
    hkRefPtr<hkReferencedObject> m_mesh;   // +0x70
    hkArray<unsigned char> m_meshAsTagfile; // +0x78
    char pad88[8];
};

hkDisplayMesh::~hkDisplayMesh()
{
}
}   // namespace ns_hkDisplayMesh_dtor
#pragma pop_macro("HKBASE")
