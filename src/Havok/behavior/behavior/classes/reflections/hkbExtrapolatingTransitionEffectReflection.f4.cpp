// Functions of Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141de3660
namespace ns_hkbBlendingTransitionEffect_dtor {
// src: PC_PDB_2019 0x141de3660
struct Allocator
{
    struct VTable
    {
        void* slots[4];
        void (*bufFree)(Allocator* self, void* p, int numBytes) throw(); // +0x20
    };
    VTable* vtbl;
};
extern Allocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

template <class T> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    __forceinline ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_s_alloc.vtbl->bufFree(&hkContainerHeapAllocator_s_alloc, m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

class __declspec(novtable) hkReferencedObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual void V1();
    virtual void V2();
    virtual void deleteThisReferencedObject() const throw(); // slot 3
    void removeReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long updated;
            for (;;)
            {
                long old = m_countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
            if ((unsigned short)updated == 0)
                deleteThisReferencedObject();
        }
    }
    union
    {
        mutable long m_countAndSize;
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

template <class T> class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkbGenerator
{
public:
    virtual ~hkbGenerator();
    char pad08[0x88];
};

class __declspec(novtable) hkbTransitionEffect : public hkbGenerator
{
public:
    hkRefPtr<hkReferencedObject> m_ref; // +0x90
    char pad98[0x10];
};

struct Pose { char data[0x30]; };

class __declspec(novtable) hkbBlendingTransitionEffect : public hkbTransitionEffect
{
public:
    virtual ~hkbBlendingTransitionEffect();
    char padA8[0x120 - 0xa8];
    hkArray<Pose> m_characterPoseAtBeginningOfTransition; // +0x120
    char pad130[0x10];
};

hkbBlendingTransitionEffect::~hkbBlendingTransitionEffect()
{
}
}   // namespace ns_hkbBlendingTransitionEffect_dtor
