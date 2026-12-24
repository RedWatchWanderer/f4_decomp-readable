// Functions of Havok/physics/physics/extensions/charactercontrol/proxy/hknpCharacterProxy_Manifold in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a8b000
namespace ns_hknpCharacterProxyInternals_createConstraintsFromManifold {
struct Object;
struct Object2;
struct StackObj60;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    uint8_t pad1c[0xb4];
    unsigned char md0;
    uint8_t padd1[0x1b];
    int mec;
    uint8_t padf0[0x30];
    float m120;
};

struct Object2
{
    void* m0;
    int m8;
    int mc;
};

struct StackObj60
{
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, void*, int, int);
void hknpCharacterProxyInternals_createSurfaceConstraint(Object*, void*, float, void*);
void hknpCharacterProxyInternals_addMaxSlopePlane(void*, float, void*, int, Object2*);

void hknpCharacterProxyInternals_createConstraintsFromManifold(Object* apArg1, float apArg2, Object2* apArg3)
{
    StackObj60 tmp;
    int value = apArg1->m18;
    int count = 0;
    __int64 offset = 0;
    (&apArg3->m8)[0] = value;
    (&apArg3->m8)[0] = value;
    if (value > 0)
    {
        __int64 r14v = 0;
        do
        {
            hknpCharacterProxyInternals_createSurfaceConstraint(apArg1, (uint8_t*)apArg1->m10 + r14v, apArg2, (uint8_t*)apArg3->m0 + r14v);
            hknpCharacterProxyInternals_addMaxSlopePlane(&tmp, apArg1->m120, &apArg1->md0, count, apArg3);
            count = count + 1;
            r14v = r14v + 0x40;
        } while (count < value);
        offset = r14v;
    }
    if (((int)((apArg3->mc & 0x3fffffff) - apArg3->m8)) < apArg1->mec && ((int)(apArg3->mc & 0x3fffffff)) < ((int)(apArg1->mec + apArg3->m8)))
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg3, (((int)(apArg1->mec + apArg3->m8)) < ((int)((apArg3->mc & 0x3fffffff) + (apArg3->mc & 0x3fffffff))) ? (apArg3->mc & 0x3fffffff) + (apArg3->mc & 0x3fffffff) : apArg1->mec + apArg3->m8), 0x40);
    }
}
}   // namespace ns_hknpCharacterProxyInternals_createConstraintsFromManifold

// @f4 0x141a8b3d0
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hknpCharacterProxyInternals_addMaxSlopePlane {
// src: Havok reciprocal square root constants
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

// src: Havok surface constraint layout and member roles
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    float m_staticFriction;
    float m_dynamicFriction;
    float m_extraUpStaticFriction;
    float m_extraDownStaticFriction;
    int m_priority;
};

class hknpCharacterProxyInternals
{
public:
    static hkBool addMaxSlopePlane(float maxSlopeCos, const hkVector4f& up, int index,
                                  hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>& constraints);
};

// src: PC_PDB_2019 0x141a8b3d0
hkBool hknpCharacterProxyInternals::addMaxSlopePlane(
    float maxSlopeCos, const hkVector4f& up, int index,
    hkArray<hkSurfaceConstraintInfo, hkContainerHeapAllocator>& constraints)
{
    const hkSimdFloat32 slopeCos = constraints[index].m_plane.dot<3>(up);
    const hkSimdFloat32 maxCos = hkSimdFloat32::fromFloat(maxSlopeCos);
    const hkSimdFloat32 minCos = hkSimdFloat32::fromFloat(0.01f);
    const hkVector4fComparison belowMax = slopeCos.less(maxCos);
    const hkVector4fComparison aboveMin = slopeCos.greater(minCos);
    hkVector4fComparison needsSlopePlane;
    needsSlopePlane.setAnd(aboveMin, belowMax);
    if (needsSlopePlane.anyIsSet())
    {
        hkSurfaceConstraintInfo& slopeConstraint = constraints.expandOne();
        slopeConstraint = constraints[index];
        slopeConstraint.m_plane.subMul(up, slopeCos);
        slopeConstraint.m_plane.normalize<3>();
        return true;
    }

    return false;
}
}   // namespace ns_hknpCharacterProxyInternals_addMaxSlopePlane
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141a8b930
namespace ns_hkAllocateStack_hknpCharacterProxy_Contact {
// src: PC_PDB_2019 0x141a8b930

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern int hkMemoryRouter_s_memoryRouter;

class Contact {
public:
    char m_pad[64];
};

class hkLifoAllocator {
public:
    char m_pad[0x10];
    int m_maxSize;
    char* m_current;
    char* m_end;

protected:
    void* allocateFromNewSlab(int nbytes);

    friend Contact* hkAllocateStack_hknpCharacterProxy_Contact(int n, char const* what);
};

Contact* hkAllocateStack_hknpCharacterProxy_Contact(int n, char const* what) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = n * static_cast<int>(sizeof(Contact));
    int aligned = (bytes + 0x7f) & ~0x7f;
    char* pointer = allocator->m_current;
    char* newPointer = pointer + aligned;
    if (aligned > allocator->m_maxSize || newPointer > allocator->m_end)
        return static_cast<Contact*>(allocator->allocateFromNewSlab(aligned));
    allocator->m_current = newPointer;
    return reinterpret_cast<Contact*>(pointer);
}
}   // namespace ns_hkAllocateStack_hknpCharacterProxy_Contact

// @f4 0x141a8b980
namespace ns_hkDeallocateStack_hknpCharacterProxy_Contact {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element {
    char bytes[0x40];
};

// src: PC_PDB_2019 0x141a8b980 (hkDeallocateStack<hknpCharacterProxy::Contact>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_hknpCharacterProxy_Contact(Element* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpCharacterProxy_Contact

// @f4 0x141a8ba70
namespace ns_hkLocalArray_hknpCharacterProxy_Contact_dtor {
// src: placeholder name for hkLocalArray destructor hkLocalArray_hknpCharacterProxy_Contact_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 6) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 6));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_hknpCharacterProxy_Contact_dtor

// @f4 0x141a8bbb0
namespace ns_hkArrayBase_hknpCharacterProxy_Contact_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a8bbb0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_Contact_reserve

// @f4 0x141a8bc00
namespace ns_hkArrayBase_hknpCharacterProxy_Contact_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a8bc00
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_Contact_setSize

// @f4 0x141a8bcc0
namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141a8bcc0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141a8bcc0
template <>
hkResult hkArray<Elem, Alloc_141a8bcc0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141a8bcc0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkSurfaceConstraintInfo_hkContainerHeapAllocator_reserve

// @f4 0x141a8bd60
namespace ns_hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141a8bd60 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[64];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141a8bd60
template <>
void hkArray<Elem, Alloc_141a8bd60>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141a8bd60::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hknpCharacterProxy_Contact_hkContainerHeapAllocator_setSize
