// Functions of bspathfinding/BSPathingRestrictions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1425622d0  bspathfinding/BSPathingRestrictions.cpp:38

void BSTArrayHeapAllocator_ctor(void* member);
void BSTArrayBase_ctor(void* member);

// Pathing data source.  src: PC_PDB_2019 (class name)
class BSPathingStreamRead {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool DoRead(uint32_t& value);
};

// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(static_cast<Allocator*>(this));
        BSTArrayBase_ctor(static_cast<BSTArrayBase*>(this));
    }
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
    BSTArrayRefCounted() : refCount(0) {}

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount();

    long refCount;
};

// src: PC_PDB_2019 (class name)
class BSPathingAvoidNode {
public:
    // src: PC_PDB_2019 0x1425196a0
    void Read(BSPathingStreamRead& stream);

private:
    // The fields are not identified yet.
    NiPoint3 unk00;
    NiPoint3 unk0C;
    NiPoint3 unk18;
};

// src: PC_PDB_2019 (class name)
class BSPathingAvoidNodeArray : public BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
    // src: PC_PDB_2019 0x140f56600
    bool SetSize(uint32_t count);
};

// src: PC_PDB_2019 (class name from callee symbols)
struct BSTSmartPointerIntrusiveRefCount {
};

// src: PC_PDB_2019 (template from callee symbols)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class BSPathingSearchAreaRestrictions {
public:
    // src: PC_PDB_2019 0x14256bcc0
    void Read(BSPathingStreamRead& stream);
};

// src: PC_PDB_2019 (class name)
class BSPathingRestrictions {
public:
    void Read(BSPathingStreamRead& stream);

    BSTSmartPointer<BSPathingAvoidNodeArray> avoidNodes;
    BSPathingSearchAreaRestrictions searchArea;
};

// src: PC_PDB_2019 0x1425622d0
void BSPathingRestrictions::Read(BSPathingStreamRead& arStream)
{
    uint32_t icount = 0;
    arStream.DoRead(icount);
    if (icount) {
        avoidNodes = new (MemoryManager::Instance().Allocate(sizeof(BSPathingAvoidNodeArray), 0, false)) BSPathingAvoidNodeArray();
        avoidNodes->SetSize(icount);
        for (uint32_t i = 0; i < icount; ++i) {
            static_cast<BSPathingAvoidNode*>(avoidNodes->data)[i].Read(arStream);
        }
    }
    searchArea.Read(arStream);
}
