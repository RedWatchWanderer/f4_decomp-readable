// Functions of Havok/behavior/behavior/variables/hkbVariableValueSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include <xmmintrin.h>
#include "shared/HkReferencedObject.h"
#include "shared/hkbVariableValue.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "types/hkbEventPayload.h"

// @f4 0x1418dea30  Havok/behavior/behavior/variables/hkbVariableValueSet.cpp:13
namespace ns_hkbVariableValueSet_setObject {
struct hkbVariableValueSet;
struct Object2;

struct hkbVariableValueSet
{
    uint8_t pad0[0x10];
    hkbVariableValue* m_wordVariableValues_m_data; // +0x10
    uint8_t pad18[0x18];
    hkRefVariant* m_variantVariableValues_m_data; // +0x30
    void setObject(int apArg2, hkReferencedObject* apArg3);
};

struct Object2
{
    void* m0; // +0x0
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

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->deleteThisReferencedObject();
        }
    }
}

void hkbVariableValueSet::setObject(int variableIndex, hkReferencedObject* obj)
{
    Object2* sub = (Object2*)((uint8_t*)m_variantVariableValues_m_data + (__int64)((int*)m_wordVariableValues_m_data)[(__int64)variableIndex] * 8);
    if ((void*)(m_variantVariableValues_m_data)[(__int64)((int*)m_wordVariableValues_m_data)[(__int64)variableIndex]] != obj && sub->m0 != obj)
    {
        if (obj != 0)
        {
            HkAddReference(obj);
        }
        if (sub->m0 != 0)
        {
            HkRemoveReference(sub->m0);
        }
        sub->m0 = obj;
    }
}
}   // namespace ns_hkbVariableValueSet_setObject

// @f4 0x1418def00  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkbVariableValue {
struct hkMemoryAllocator {
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* bufAlloc(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkbVariableValue(hkMemoryAllocator* object, int& reqNumInOut)
{
    int scaled = reqNumInOut * 4;
    void* result = object->bufAlloc(&scaled);
    reqNumInOut = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbVariableValue

// @f4 0x1418df050  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_operator_assign {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[3];
    void* (*bufAlloc)(hkMemoryAllocator* self, int& reqNumBytesInOut);   // 0x18
    void (*bufFree)(hkMemoryAllocator* self, void* p, int numBytes);     // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void* bufAlloc(int& reqNumBytesInOut) { return vtbl->bufAlloc(this, reqNumBytesInOut); }
    void bufFree(void* p, int numBytes) { vtbl->bufFree(this, p, numBytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


struct hkArray_hkbVariableValue
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    // src: PC_PDB_2019 0x1418df050
    hkArray_hkbVariableValue& operator=(const hkArray_hkbVariableValue& a);

    hkbVariableValue* m_data;       // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0C
};

hkArray_hkbVariableValue& hkArray_hkbVariableValue::operator=(const hkArray_hkbVariableValue& a)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_s_alloc.bufFree(m_data, capacity * (int)sizeof(hkbVariableValue));
        int numBytes = a.m_size * (int)sizeof(hkbVariableValue);
        m_data = (hkbVariableValue*)hkContainerHeapAllocator_s_alloc.bufAlloc(numBytes);
        m_capacityAndFlags = numBytes / (int)sizeof(hkbVariableValue);
    }
    int n = a.m_size;
    m_size = n;
    hkbVariableValue* dst = m_data;
    const hkbVariableValue* src = a.m_data;
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
    return *this;
}
}   // namespace ns_hkArray_hkbVariableValue_hkContainerHeapAllocator_operator_assign

// @f4 0x1418df100  Havok/common/base/types/hkRefVariant.inl:37
namespace ns_hkRefVariant_operator_assign_hkReferencedObject {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hkRefVariant;

struct hkRefVariant
{
    void operator=(void* o);
    void* m_pntr; // +0x0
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

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->deleteThisReferencedObject();
        }
    }
}

// src: PC_PDB_2019 0x1418df100
void hkRefVariant::operator=(void* o)
{
    if (this->m_pntr != o)
    {
        if (o != 0)
        {
            HkAddReference(o);
        }
        if (this->m_pntr != 0)
        {
            HkRemoveReference(this->m_pntr);
        }
        this->m_pntr = o;
    }
}
}   // namespace ns_hkRefVariant_operator_assign_hkReferencedObject

// @f4 0x1418df1a0  Havok/common/base/container/array/hkarray.inl:274
// src: PC_PDB_2019 0x1418df1a0
template void hkArrayBase<hkRefVariant>::_pushBack(hkMemoryAllocator&, const hkRefVariant&);

// @f4 0x1418df230  Havok/common/base/container/array/hkarray.inl:76
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t m_enum;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int m_size;
    uint32_t m_capacityAndFlags;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkRefVariant_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->m_enum = 0;
    }
    return slot;
}

// @f4 0x1418df280  Havok/common/base/container/array/hkarray.inl:319
template void hkArrayBase<hkRefVariant>::_setSize(hkMemoryAllocator&, int, const hkRefVariant&);

// @f4 0x1418df3f0  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkbVariableValue_copyFromArray {
struct hkbVariableValue {
    uint32_t f[1];   // size 0x4
};
}   // namespace ns_hkArrayBase_hkbVariableValue_copyFromArray
template hkArrayBase<ns_hkArrayBase_hkbVariableValue_copyFromArray::hkbVariableValue>& hkArrayBase<ns_hkArrayBase_hkbVariableValue_copyFromArray::hkbVariableValue>::copyFromArray(hkMemoryAllocator&, const hkArrayBase<ns_hkArrayBase_hkbVariableValue_copyFromArray::hkbVariableValue>&, hkTrait::TraitBool<1>);

// @f4 0x1418df4b0  Havok/common/base/container/array/hkarray.h:345
template void hkArray<hkRefVariant, hkContainerHeapAllocator>::pushBack(const hkRefVariant&);

// @f4 0x1418df540  Havok/common/base/container/array/hkarray.h:349
template void hkArray<hkRefVariant, hkContainerHeapAllocator>::setSize(int, const hkRefVariant&);
