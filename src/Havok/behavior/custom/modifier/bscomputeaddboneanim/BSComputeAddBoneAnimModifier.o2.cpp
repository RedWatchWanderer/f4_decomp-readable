// Functions of Havok/behavior/custom/modifier/bscomputeaddboneanim/BSComputeAddBoneAnimModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141f631c0
namespace ns_BSComputeAddBoneAnimModifier_ctor_BSComputeAddBoneAnimModifier {
// Copy constructor of the behaviour-graph modifier that stores a bone index and
// copies the local-space pose outputs.  // src: PDB 1.10.155

// Havok behaviour-graph node hierarchy.  // src: PDB 1.10.155
struct __declspec(align(16)) hkVector4f
{
    __m128 m_quad;

    hkVector4f &operator=(const hkVector4f &v)
    {
        m_quad = v.m_quad;
        return *this;
    }
};

struct __declspec(align(8)) hkbBindable
{
    void *__vftable;
    unsigned int m_memSizeAndRefCount;
    int m_pad0c;
    void *m_variableBindingSet;
    void *m_cachedBindablesData;
    int m_cachedBindablesSize;
    int m_cachedBindablesCapacityAndFlags;
    char m_areBindablesCached;
    char m_hasEnableChanged;
    char m_pad2a[6];
};

struct __declspec(align(8)) hkbNode : hkbBindable
{
    unsigned __int64 m_userData;
    const char *m_name;
    unsigned __int16 m_id;
    char m_cloneState;
    unsigned char m_type;
    char m_pad44[4];
    void *m_nodeInfo;
};

struct __declspec(align(8)) hkbModifier : hkbNode
{
    char m_enable;
    char m_padModifier[3];
    int m_pad54;
};

struct __declspec(align(16)) BSComputeAddBoneAnimModifier : hkbModifier
{
    __int16 m_boneIndex;
    char m_pad5a[6];
    hkVector4f m_translationLSOut;
    hkVector4f m_rotationLSOut;
    hkVector4f m_scaleLSOut;
    char *m_pSkeletonMemory;

    BSComputeAddBoneAnimModifier(const BSComputeAddBoneAnimModifier &mod);
};

extern "C" const unsigned char hkbModifier_vftable[];
extern "C" const unsigned char BSComputeAddBoneAnimModifier_vftable[];
extern void hkbNode_ctor_hkbNode(void *self, const void *mod);

BSComputeAddBoneAnimModifier::BSComputeAddBoneAnimModifier(const BSComputeAddBoneAnimModifier &mod)
{
    hkbNode_ctor_hkbNode(this, &mod);
    this->__vftable = (void *)hkbModifier_vftable;
    this->m_enable = mod.m_enable;
    this->__vftable = (void *)BSComputeAddBoneAnimModifier_vftable;
    this->m_boneIndex = mod.m_boneIndex;
    this->m_translationLSOut = mod.m_translationLSOut;
    this->m_rotationLSOut = mod.m_rotationLSOut;
    this->m_scaleLSOut = mod.m_scaleLSOut;
    this->m_userData |= 1;
    this->m_pSkeletonMemory = nullptr;
}
}   // namespace ns_BSComputeAddBoneAnimModifier_ctor_BSComputeAddBoneAnimModifier

// @f4 0x141f63250
namespace ns_BSComputeAddBoneAnimModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSComputeAddBoneAnimModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSComputeAddBoneAnimModifier_operator_new

// @f4 0x141f63280
namespace ns_BSComputeAddBoneAnimModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSComputeAddBoneAnimModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSComputeAddBoneAnimModifier_operator_delete

// @f4 0x141f632d0
namespace ns_BSComputeAddBoneAnimModifier_scalar_deleting_dtor {
void hkbNode_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSComputeAddBoneAnimModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSComputeAddBoneAnimModifier(void* object, uint32_t flags) {
    hkbNode_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 160 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSComputeAddBoneAnimModifier_scalar_deleting_dtor
