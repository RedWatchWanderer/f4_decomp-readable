// Functions of shared/extradata/ExtraDataCell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14007f160
namespace ns_ExtraHavok_dtor {
// src: RTTI (the listing's vtable symbols ??_7ExtraHavok@@6B@ and ??_7BSExtraData@@6B@ name the class).

class NiRefObject
{
public:
    virtual ~NiRefObject() {}
    virtual void DeleteThis() {}

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }

    void DecRefCount()
    {
        long refCount = _InterlockedDecrement(&uiRefCount);
        if (refCount == 0)
            DeleteThis();
    }

    long uiRefCount; // 0x08
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(nullptr) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    NiPointer& operator=(T* rhs)
    {
        if (pObject != rhs) {
            if (rhs)
                rhs->IncRefCount();
            T* pOld = pObject;
            pObject = rhs;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* pObject; // 0x00
};

class bhkWorld : public NiRefObject
{
};

class bhkRigidBody : public NiRefObject
{
};

class BSExtraData
{
public:
    virtual ~BSExtraData() {}
    virtual int GetType() const { return 0; }

    BSExtraData* next;   // 0x08
    long         unk10;  // 0x10
    long         unk14;  // 0x14
};

class ExtraHavok : public BSExtraData
{
public:
    virtual ~ExtraHavok();

    NiPointer<bhkWorld>     world; // 0x18
    NiPointer<bhkRigidBody> body;  // 0x20
};

ExtraHavok::~ExtraHavok()
{
    body = nullptr;
    world = nullptr;
}
}   // namespace ns_ExtraHavok_dtor
