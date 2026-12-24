// Functions of Havok/behavior/custom/generator/bsboneswitch/BSBoneSwitchGeneratorBoneData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141f621d0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_BSBoneSwitchGeneratorBoneData_ctor_BSBoneSwitchGeneratorBoneData {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // A copy starts with one reference and no recorded size.  src: reasoned
    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkbBindable(const hkbBindable& other) :
        hkReferencedObject(other), m_variableBindingSet(other.m_variableBindingSet), m_areBindablesCached(false),
        m_hasEnableChanges(false)
    {
    }
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    hkArray<hkbBindable*> m_cachedBindables;               // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkReferencedObject {
};
// A weight for every bone.  src: modding community (Buffout 4 PDB)
class hkbBoneWeightArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneWeightArray(const hkbBoneWeightArray& other);
    uint8_t m_boneWeights[0x10];
};

// One generator of a bone switch and the bones it drives.  src: PC_PDB_2019 (class name, field names and types)
class BSBoneSwitchGeneratorBoneData : public hkbBindable {
private:
    // src: PC_PDB_2019 0x141f621d0
    BSBoneSwitchGeneratorBoneData(const BSBoneSwitchGeneratorBoneData& arToCopy);
public:
    hkbGenerator* m_pGenerator;                     // +30
    hkRefPtr<hkbBoneWeightArray> m_spBoneWeight;   // +38
};

// Copies the bone data; weights with bindings get their own copy.  src: PC_PDB_2019 0x141f621d0
BSBoneSwitchGeneratorBoneData::BSBoneSwitchGeneratorBoneData(const BSBoneSwitchGeneratorBoneData& arToCopy) :
    hkbBindable(arToCopy), m_pGenerator(arToCopy.m_pGenerator)
{
    m_pGenerator->addReference();
    if (arToCopy.m_spBoneWeight) {
        if (!arToCopy.m_spBoneWeight->m_variableBindingSet)
            m_spBoneWeight = arToCopy.m_spBoneWeight;
        else
            m_spBoneWeight.setAndDontIncrementRefCount(new hkbBoneWeightArray(*arToCopy.m_spBoneWeight));
    }
}
}   // namespace ns_BSBoneSwitchGeneratorBoneData_ctor_BSBoneSwitchGeneratorBoneData
#pragma pop_macro("HK_FORCE_INLINE")
