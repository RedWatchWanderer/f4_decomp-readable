// Functions of Havok/common/base/object/hkSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x14175b610
namespace ns_hkSingletonInitNode_populate {
struct hkSingletonInitNode
{
    const char* m_name;
    void* m_createFunc;
    hkSingletonInitNode* m_next;
    void** m_value;
};

struct hkStringMapOperations
{
    uint8_t dummy;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void*, hkStringMapOperations);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);
hkSingletonInitNode* hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, const char*, uint64_t);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, const char*, const hkSingletonInitNode*);

struct hkCachedHashMap
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    int m_capacity;
    int m_pad;

    hkCachedHashMap(hkStringMapOperations ops = hkStringMapOperations())
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(this, ops);
    }
    ~hkCachedHashMap()
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(this);
    }
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void hkSingletonInitNode_populate(hkSingletonInitNode* dstBase, const hkSingletonInitNode* srcBase)
{
    hkCachedHashMap srcNodeFromName;
    if (srcBase != 0)
    {
        do
        {
            hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&srcNodeFromName, srcBase->m_name, srcBase);
            srcBase = srcBase->m_next;
        } while (srcBase != 0);
    }
    if (dstBase != 0)
    {
        do
        {
            hkSingletonInitNode* s = hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&srcNodeFromName, dstBase->m_name, 0);
            if (s != 0)
            {
                *dstBase->m_value = *s->m_value;
                if (*dstBase->m_value != 0)
                {
                    HkAddReference(*dstBase->m_value);
                }
            }
            dstBase = dstBase->m_next;
        } while (dstBase != 0);
    }
}
}   // namespace ns_hkSingletonInitNode_populate

// @f4 0x14175b6e0
namespace ns_hkSingletonInitNode_depopulate {
typedef uint64_t hkUlong;

struct hkContainerHeapAllocator
{
};

struct hkStringMapOperations
{
};

template <typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    // src: PC_PDB_2019 0x1417c88c0
    hkCachedHashMap(OPS ops);
    // src: PC_PDB_2019 0x1417c8910
    ~hkCachedHashMap();
    // src: PC_PDB_2019 0x1417c8ee0
    void insert(hkUlong key, hkUlong val);
    // src: PC_PDB_2019 0x1417c8e30
    hkUlong getWithDefault(hkUlong key, hkUlong def) const;

private:
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};

template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    // src: PC_PDB_2019 0x14175b800
    hkStringMap() : m_map(hkStringMapOperations()) {}

    void insert(const char* key, V val) { m_map.insert(hkUlong(key), hkUlong(val)); }

    V getWithDefault(const char* key, V def) const { return V(m_map.getWithDefault(hkUlong(key), hkUlong(def))); }

private:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    // src: PC_PDB_2019 0x140026ed0
    virtual void __first_virtual_table_function__();
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const void* getClassType() const; // src: reasoned name

    // src: PC_PDB_2019 0x1400273b0
    void removeReference() const
    {
        if (uint16_t(m_memSizeAndRefCount >> 16) != 0)
        {
            uint32_t oldValue;
            uint32_t newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), long(newValue), long(oldValue))) != oldValue);
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

protected:
    // src: PC_PDB_2019 0x1414ba340
    virtual void deleteThisReferencedObject() const;

    mutable uint32_t m_memSizeAndRefCount;
};

struct hkSingletonInitNode
{
    const char* m_name;
    void* m_createFunc;
    hkSingletonInitNode* m_next;
    hkReferencedObject** m_value;

    // src: PC_PDB_2019 0x14175b6e0
    static void depopulate(hkSingletonInitNode* dstNodes, const hkSingletonInitNode* srcNodes);
};

// src: PC_PDB_2019 0x14175b6e0
void hkSingletonInitNode::depopulate(hkSingletonInitNode* dstNodes, const hkSingletonInitNode* srcNodes)
{
    hkStringMap<const hkSingletonInitNode*> srcMap;
    for (const hkSingletonInitNode* src = srcNodes; src != 0; src = src->m_next)
    {
        srcMap.insert(src->m_name, src);
    }
    for (hkSingletonInitNode* dst = dstNodes; dst != 0; dst = dst->m_next)
    {
        if (srcMap.getWithDefault(dst->m_name, 0))
        {
            if (*dst->m_value)
            {
                (*dst->m_value)->removeReference();
            }
            *dst->m_value = 0;
        }
    }
}
}   // namespace ns_hkSingletonInitNode_depopulate
