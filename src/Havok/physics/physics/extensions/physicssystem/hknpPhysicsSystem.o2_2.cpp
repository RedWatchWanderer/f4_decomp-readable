// Functions of Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x1414df400
namespace ns_updateConstraintBodiesCollisionFilters {
static inline uint32_t getLayer(uint32_t info) { return info & 0x1f; }
static inline uint32_t getSubSystemId(uint32_t info) { return (info >> 5) & 0x1f; }
static inline uint32_t getSubSystemDontCollideWith(uint32_t info) { return (info >> 10) & 0x1f; }

static inline uint32_t calcFilterInfo(uint32_t layer, uint32_t systemGroup, uint32_t subSystemId, uint32_t subSystemDontCollideWith)
{
    return layer | (subSystemId << 5) | (subSystemDontCollideWith << 10) | (systemGroup << 15);
}

// src: PC_PDB_2019 0x1414df400
void updateConstraintBodiesCollisionFilters(uint32_t& childCollisionFilterInfo, uint32_t& parentCollisionFilterInfoB, uint32_t groupFilterSystemGroup, uint32_t& subSystemId)
{
    uint32_t child = childCollisionFilterInfo;
    uint32_t parent = parentCollisionFilterInfoB;
    uint32_t childSubSystemId = getSubSystemId(child);
    uint32_t parentSubSystemId = getSubSystemId(parent);
    uint32_t childDontCollide = getSubSystemDontCollideWith(child);
    uint32_t parentDontCollide = getSubSystemDontCollideWith(parent);
    uint32_t childLayer = getLayer(child);
    uint32_t parentLayer = getLayer(parent);

    if (childSubSystemId == 0)
        childSubSystemId = subSystemId++;
    if (parentSubSystemId == 0)
        parentSubSystemId = subSystemId++;
    if (childDontCollide == 0)
        childDontCollide = parentSubSystemId;
    else
        parentDontCollide = childSubSystemId;

    childCollisionFilterInfo = calcFilterInfo(childLayer, groupFilterSystemGroup, childSubSystemId, childDontCollide);
    parentCollisionFilterInfoB = calcFilterInfo(parentLayer, groupFilterSystemGroup, parentSubSystemId, parentDontCollide);
}
}   // namespace ns_updateConstraintBodiesCollisionFilters

// @f4 0x1414df520
namespace ns_hkArrayUtil_construct_hknpMotionProperties {
namespace hkTrait { template <int B> struct TraitBool {}; }

struct hknpMotionPropertiesId { enum Preset { PRESET_DEFAULT = 0, PRESET_CUSTOM = 1 }; };

class hknpMotionProperties
{
public:
    unsigned int m_isExclusive;
    unsigned char m_reserved[60];
    void setPreset(hknpMotionPropertiesId::Preset preset, float gravity, float timeFactor);
};

struct hkArrayUtil
{
    template <typename T> static void construct(T* t, int n, hkTrait::TraitBool<0> formal);
};

// src: PC_PDB_2019 0x1414df520
template <typename T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<0> formal)
{
    (void)formal;
    intptr_t count = n;
    if (n > 0)
    {
        do
        {
            if (t)
            {
                t->m_isExclusive = 0;
                t->setPreset(hknpMotionPropertiesId::PRESET_CUSTOM, 9.81f, 1.0f);
            }
            ++t;
        } while (--count != 0);
    }
}

template void hkArrayUtil::construct<hknpMotionProperties>(hknpMotionProperties*, int, hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_construct_hknpMotionProperties

// @f4 0x1414df610
namespace ns_hkArrayUtil_constructWithArray_hknpMaterial {
void hknpMaterial_ctor_hknpMaterial(unsigned __int64, unsigned __int64);

void hkArrayUtil_constructWithArray_hknpMaterial(unsigned __int64 apArg1, int apArg2, unsigned __int64 apArg3)
{
    if (apArg2 > 0)
    {
        unsigned __int64 cur = apArg1;
        unsigned __int64 cur2 = (unsigned int)apArg2;
        do
        {
            if (cur != 0)
            {
                hknpMaterial_ctor_hknpMaterial(cur, (apArg3 - apArg1) + cur);
            }
            cur = cur + 0x50;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
}
}   // namespace ns_hkArrayUtil_constructWithArray_hknpMaterial

// @f4 0x1414df830
namespace ns_hkAllocateStack_int {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void* blockAlloc(int numBytes)
    {
        char* p = (char*)m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= (char*)m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x1414df830
template<typename T>
T* hkAllocateStack(int n, const char* what);

template<>
int* hkAllocateStack<int>(int n, const char* what)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (n * (int)sizeof(int) + 127) & 0xffffff80;
    return (int*)allocator->blockAlloc(numBytes);
}
}   // namespace ns_hkAllocateStack_int

// @f4 0x1414df880
namespace ns_hkAllocateStack_hknpPhysicsSystem {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void* blockAlloc(int numBytes)
    {
        char* p = (char*)m_cur;
        char* next = p + numBytes;
        if (numBytes <= m_slabSize && next <= (char*)m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
};

struct hknpConstraintIdDiscriminant {};

template <typename T, T N, typename D>
struct hkHandle
{
    T m_value;
};

typedef hkHandle<uint32_t, 2147483647u, hknpConstraintIdDiscriminant> ConstraintId;

// src: PC_PDB_2019 0x1414df880
template <typename T>
T* hkAllocateStack(int n, const char* what);

template <>
ConstraintId* hkAllocateStack<ConstraintId>(int n, const char* what)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (n * (int)sizeof(ConstraintId) + 127) & 0xffffff80;
    return (ConstraintId*)allocator->blockAlloc(numBytes);
}
}   // namespace ns_hkAllocateStack_hknpPhysicsSystem

// @f4 0x1414df8d0
namespace ns_hkDeallocateStack_int {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x1414df8d0
void hkDeallocateStack_int(int* ptr, int n)
{
    int numBytes = (n * 4 + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(ptr) + alignedBytes) == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        hkLifoAllocator_slowBlockFree(lifo, ptr, alignedBytes);
    }
}
}   // namespace ns_hkDeallocateStack_int

// @f4 0x1414df940
namespace ns_hkDeallocateStack_hkHandle_u_int_2147483647_hknpConstraintIdDiscriminant_int {
extern "C" DWORD hkMemoryRouter_s_memoryRouter;

struct hknpConstraintIdDiscriminant
{
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkLifoAllocator
{
public:
    void blockFree(void* p, int numBytes)
    {
        int aligned = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && (char*)p + aligned == m_current && m_first != p)
        {
            m_current = (char*)p;
        }
        else
        {
            slowBlockFree(p, aligned);
        }
    }

protected:
    void slowBlockFree(void* p, int numBytes);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
    char* m_first;
};

// src: PC_PDB_2019 0x1414df940
template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
    int numBytes = (int(n * sizeof(T)) + 0x7f) & ~0x7f;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    allocator->blockFree(ptr, numBytes);
}

template void hkDeallocateStack<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> >(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>*, int);
}   // namespace ns_hkDeallocateStack_hkHandle_u_int_2147483647_hknpConstraintIdDiscriminant_int
