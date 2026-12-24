// Functions of bsshader/shaders/BSDistantTreeShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x142888ef0
namespace ns_BSDistantTreeShaderProperty_CreateClone {
// BSDistantTreeShaderProperty::CreateClone
// src: PC_PDB_2019 0x142888ef0


class NiCloningProcess;

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) throw() : m_pObject(pObject) { // Q14:
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }

    NiPointer<T>& operator=(T* pObject) throw() { // Q14:
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject) {
                pObject->IncRefCount();
            }
            m_pObject = pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer<T>& operator=(const NiPointer<T>& ptr) throw() { // Q14:
        T* pOld = m_pObject;
        T* pNew = ptr.m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

protected:
    T* m_pObject;
};

class NiObject {
public:
    static void* operator new(size_t size) {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* p) {
        MemoryManager::Instance().Deallocate(p, false);
    }

    virtual void _dtorSlot0();
    virtual void DeleteThis() throw(); // Q14:
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void IncRefCount() throw() { // Q14:
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    unsigned int DecRefCount() throw() { // Q14:
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!uiCount) {
            DeleteThis();
        }
        return uiCount;
    }

    unsigned int m_uiRefCount;
    uint32_t pad_0c;
};

class NiSourceTexture : public NiObject {
};

class BSShaderProperty : public NiObject {
public:
    BSShaderProperty() throw(); // Q14:
    void CopyMembers(BSShaderProperty* pDest, NiCloningProcess& kCloning);

    uint8_t pad_10[0x60];
};

class BSDistantTreeShaderProperty : public BSShaderProperty {
public:
    BSDistantTreeShaderProperty() throw() { // Q14:
        m_uiType = 0x4b;
        for (uint32_t i = 0; i < 1; ++i) {
            m_spTextures[i] = 0;
        }
        m_pRenderPass = 0;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    void CopyMembers(BSDistantTreeShaderProperty* pDest, NiCloningProcess& kCloning) {
        BSShaderProperty::CopyMembers(pDest, kCloning);
        for (uint32_t i = 0; i < 1; ++i) {
            m_spTextures[i] = pDest->m_spTextures[i];
        }
    }

    uint32_t m_uiType;
    NiPointer<NiSourceTexture> m_spTextures[1];
    void* m_pRenderPass;
};

NiObject* BSDistantTreeShaderProperty::CreateClone(NiCloningProcess& kCloning) {
    BSDistantTreeShaderProperty* pClone = new BSDistantTreeShaderProperty();
    CopyMembers(pClone, kCloning);
    return pClone;
}
}   // namespace ns_BSDistantTreeShaderProperty_CreateClone

// @f4 0x142888ff0
namespace ns_BSDistantTreeShaderProperty_CopyMembers {
// The engine's reference-counted base object.  src: modding community
class NiRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();

    volatile long refCount;
};

// A counted pointer to a reference-counted object.  src: modding community
template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& other) {
        T* old = object;
        T* incoming = other.object;
        if (old != incoming) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    T* object;
};

struct CopyBase;
void BSShaderProperty_CopyMembers(CopyBase* target, const CopyBase* source);

// A copyable object with a counted pointer at 0x78.
struct CopyTarget {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    NiPointer<NiRefObject> shared;
};

// Copies the base part, then shares other's counted object.
void BSDistantTreeShaderProperty_CopyMembers(CopyTarget* target, const CopyTarget* source) {
    BSShaderProperty_CopyMembers(reinterpret_cast<CopyBase*>(target), reinterpret_cast<const CopyBase*>(source));
    target->shared = source->shared;
}
}   // namespace ns_BSDistantTreeShaderProperty_CopyMembers

// @f4 0x142b4e330
namespace ns_init_BSDistantTreeShaderProperty_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDistantTreeShaderProperty_ms_RTTI;
extern TypeInfo BSShaderProperty_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSDistantTreeShaderProperty type by name.  src: STRING "BSDistantTreeShaderProperty"
void init_BSDistantTreeShaderProperty_ms_RTTI()
{
    NiRTTI_ctor(&BSDistantTreeShaderProperty_ms_RTTI, "BSDistantTreeShaderProperty", &BSShaderProperty_ms_RTTI);
}
}   // namespace ns_init_BSDistantTreeShaderProperty_ms_RTTI
