// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141dad070
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSClothUtils_BSTransformSet_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

extern void* hkContainerHeapAllocator_s_alloc;

struct BufferAllocator
{
    virtual void unk00();
    virtual void slot01();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* buffer, int numBytes);
};

template <class T>
struct Object
{
    ~Object() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            reinterpret_cast<BufferAllocator*>(&hkContainerHeapAllocator_s_alloc)->unk20(
                m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000);
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Transform
{
    char m_storage[0x30];
};

struct BitField
{
    Object<uint32_t> m_words;
    int m_numBitsAndFlags;
};

struct ReferencedObject
{
    virtual void unk00();
    virtual void slot01();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_refCountAndSize;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(&m_refCountAndSize, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    union
    {
        long m_refCountAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct SkeletonPointer
{
    ~SkeletonPointer() throw()
    {
        if (m_object)
        {
            m_object->removeReference();
        }
        m_object = 0;
    }

    ReferencedObject* m_object;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject;

class RefObject
{
public:
    virtual void unk00();
    virtual void slot01();

    void decRef()
    {
        long count0 = _InterlockedDecrement(&m_uiRefCount);
        if (count0 == 0)
        {
            slot01();
        }
    }

    long m_uiRefCount;
};

// src: PC_PDB_2019 NiNode
class NiNode : public RefObject
{
};

// src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            m_pObject->decRef();
        }
    }

    T* m_pObject;
};

// src: PC_PDB_2019 BSTArray
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray() throw()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};

template <>
BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::~BSTArray() throw();  // src: PC_PDB_2019 0x140173900
template <>
BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::~BSTArray() throw();  // src: PC_PDB_2019 0x1403d4190

struct SkinScale;
struct DeformationBone;

// src: PC_PDB_2019 0x141db2210
class hclTransformSet
{
public:
    virtual ~hclTransformSet() throw();  // src: PC_PDB_2019 0x141db2210

    char m_pad08[0x28];
};

namespace BSClothUtils
{
    // src: PC_PDB_2019 BSClothUtils::BSTransformSet
    class BSTransformSet : public hclTransformSet
    {
    public:
        virtual ~BSTransformSet();

        SkeletonPointer spSkeleton;
        NiPointer<NiNode> spUnparentedClothNode;
        BitField TransformsWritten;
        BitField TransformsNeededForScaling;
        BitField TransformsToPredict;
        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> BoneMap;
        BSTArray<SkinScale, BSTArrayHeapAllocator> SkinBoneScales;
        BSTArray<uint16_t, BSTArrayHeapAllocator> SkinBoneScalesIndices;
        BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> DeformationBoneChainA;
        BSTArray<DeformationBone, BSTArrayHeapAllocator> DeformationBoneA;
        Object<Transform> ReferencePoseFromRoot;
        Object<Transform> FrameTransforms;
        Object<Transform> LastClothUpdateResultTransforms;
        Object<Transform> ScaleFixupTransformsCache;
    };
}

// src: PC_PDB_2019 0x141dad070
BSClothUtils::BSTransformSet::~BSTransformSet()
{
}
}   // namespace ns_BSClothUtils_BSTransformSet_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
