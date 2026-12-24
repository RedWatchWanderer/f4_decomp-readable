// Functions of bsmain/BSMultiBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x141caa510
namespace ns_BSMultiBound_CreateClone {
class NiCloningProcess;

// Gamebryo's intrusive smart pointer.  src: PC_PDB_2019 (layout)
template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class key); virtual slots before CreateClone are placeholders
class NiObject : public NiRefObject {
protected:
    NiObject();                                                       // 0x141b94ee0
public:
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);    // slot 26 (+0xd0)

    void CopyMembers(NiObject* apDest, NiCloningProcess& arCloneData); // 0x141b949a0
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
};

class BSMultiBoundShape : public NiObject {
};

// src: PC_PDB_2019 (layout)
class BSMultiBound : public NiObject {
public:
    BSMultiBound() : spShape(0)
    {
        uiBoundFrameCount = 0;
        spShape = 0;
    }
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);

    volatile unsigned int uiBoundFrameCount;                          // 0x10
    NiPointer<BSMultiBoundShape> spShape;                             // 0x18
};

// src: PC_PDB_2019 0x141caa510
NiObject* BSMultiBound::CreateClone(NiCloningProcess& arCloneData)
{
    BSMultiBound* pClone = new BSMultiBound;
    CopyMembers(pClone, arCloneData);
    pClone->spShape = static_cast<BSMultiBoundShape*>(spShape->CreateClone(arCloneData));
    return pClone;
}
}   // namespace ns_BSMultiBound_CreateClone

// @f4 0x141caa7e0
namespace ns_BSMultiBound_CreateObject {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class MultiBoundBase_NiObject_ctor {
public:
    MultiBoundBase_NiObject_ctor() throw();
    virtual ~MultiBoundBase_NiObject_ctor();
    uint32_t refCount;
};

class BoundShape {
public:
    virtual ~BoundShape();
    virtual void DeleteThis();
    uint32_t refCount;
};

struct ShapeRef {
    ShapeRef() : p(0) {}
    void Reset() {
        BoundShape* old = p;
        if (old) {
            p = 0;
            if (_InterlockedDecrement((long*)&old->refCount) == 0)
                old->DeleteThis();
        }
    }
    BoundShape* p;
};

class BSMultiBound : public MultiBoundBase_NiObject_ctor {
public:
    BSMultiBound() { count = 0; shape.Reset(); }
    virtual ~BSMultiBound();
    uint32_t count;
    ShapeRef shape;
};

BSMultiBound* BSMultiBound_CreateObject()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
    if (memory)
        return new (memory) BSMultiBound;
    return 0;
}
}   // namespace ns_BSMultiBound_CreateObject
