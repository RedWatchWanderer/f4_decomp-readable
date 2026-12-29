// Functions of Havok/common/scenedata/mesh/hkxMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a88060
namespace ns_hkxMesh_dtor {
// src: PC_PDB_2019 0x141a88060

extern "C" void* hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void destroy() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;

    void removeReference() const {
        if (m_referenceCount != 0) {
            long* p = (long*)&m_memSizeAndFlags;
            long cur, next;
            do {
                cur = *p;
                next = (cur & ~0xffffL) | ((cur - 1) & 0xffffL);
            } while (_InterlockedCompareExchange(p, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                ((hkReferencedObject*)this)->destroy();
            }
        }
    }
};

class hkxMeshSection : public hkReferencedObject {
public:
    int m_dummy;
};



class hkxMesh : public hkReferencedObject {
public:
    hkArray<hkRefPtr<hkxMeshSection>> m_sections;
    hkArray<hkRefPtr<hkxMeshSection>> m_userChannelInfos;

    virtual ~hkxMesh();
};

hkxMesh::~hkxMesh() {
}
}   // namespace ns_hkxMesh_dtor
