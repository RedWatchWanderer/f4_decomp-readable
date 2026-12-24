// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>

// @f4 0x141f5b020
namespace ns_hkMemoryMeshMaterial_getClassType {
extern unsigned char hkMemoryMeshMaterialClass[];

void* hkMemoryMeshMaterial_getClassType()
{
    return hkMemoryMeshMaterialClass;
}
}   // namespace ns_hkMemoryMeshMaterial_getClassType

// @f4 0x141f5b030
namespace ns_hkMemoryMeshMaterial_getDisplacementAmount {
struct hkMemoryMeshMaterial {
    float f00, f04, f08, f0c, f10, f14, f18, f1c;
    float f20, f24, f28, f2c, f30, f34, f38, f3c;
    float f40, f44, f48, f4c, f50, f54, f58, f5c;
    float f60, f64, f68, f6c, f70, f74, f78;
    float f7c;
};

float hkMemoryMeshMaterial_getDisplacementAmount(hkMemoryMeshMaterial* p) {
    return p->f7c;
}
}   // namespace ns_hkMemoryMeshMaterial_getDisplacementAmount

// @f4 0x141f5b040
namespace ns_hkMeshMaterial_getDisplacementAmount {
// src: PC_PDB_2019 0x141f5b040
class hkMeshMaterial {
public:
    virtual float getDisplacementAmount() const;
};

float hkMeshMaterial::getDisplacementAmount() const
{
    return 0.0f;
}
}   // namespace ns_hkMeshMaterial_getDisplacementAmount

// @f4 0x141f5b050
namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_getSize {
struct Obj
{
    char pad[8];
    int f;
};

int hkArrayBase_hkRefPtr_hkMeshTexture_getSize(Obj* p)
{
    return p->f;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkMeshTexture_getSize

// @f4 0x141f5b060
namespace ns_hkMemoryMeshMaterial_getTesselationFactor {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    float value;
};
float hkMemoryMeshMaterial_getTesselationFactor(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkMemoryMeshMaterial_getTesselationFactor

// @f4 0x141f5b070
namespace ns_hkMeshMaterial_getTesselationFactor {
// src: PC_PDB_2019 0x141f5b070
class hkMeshMaterial {
public:
    virtual float getTesselationFactor() const;
};

float hkMeshMaterial::getTesselationFactor() const
{
    return 0.0f;
}
}   // namespace ns_hkMeshMaterial_getTesselationFactor

// @f4 0x141f5b080
namespace ns_hkMemoryMeshMaterial_getUserData {
class hkMemoryMeshMaterial {
public:
    virtual unsigned __int64 getUserData() const;
};

unsigned __int64 hkMemoryMeshMaterial::getUserData() const
{
    return *reinterpret_cast<const unsigned __int64*>(reinterpret_cast<const char*>(this) + 0x70);
}
}   // namespace ns_hkMemoryMeshMaterial_getUserData

// @f4 0x141f5b090
namespace ns_hkMeshMaterial_getUserData {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkMeshMaterial_getUserData();
};

int BGSActionData::hkMeshMaterial_getUserData() {
    return 0;
}
}   // namespace ns_hkMeshMaterial_getUserData

// @f4 0x141f5b0a0
namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_insertAt {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayBase_hkRefPtr_hkMeshTexture_insertAt(void*, void*, int, void*);

void hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_insertAt(void* apArg1, int apArg2, void* apArg3)
{
    hkArrayBase_hkRefPtr_hkMeshTexture_insertAt(apArg1, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}
}   // namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_insertAt

// @f4 0x141f5b0c0
namespace ns_hkMemoryMeshMaterial_setDisplacementAmount {
class hkMemoryMeshMaterial { public: unsigned int prefix[29]; float displacementAmount; virtual void setDisplacementAmount(float f); };
// src: PC_PDB_2019 0x141f5b0c0
void hkMemoryMeshMaterial::setDisplacementAmount(float f) { displacementAmount = f; }
}   // namespace ns_hkMemoryMeshMaterial_setDisplacementAmount

// @f4 0x141f5b0d0
namespace ns_hkMeshMaterial_setDisplacementAmount {
// Empty stub: returns immediately without touching any state.
void hkMeshMaterial_setDisplacementAmount() {
}
}   // namespace ns_hkMeshMaterial_setDisplacementAmount

// @f4 0x141f5b0e0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_setSize_int {
// src: PC_PDB_2019 0x141f5b0e0 (hkArray<hkRefPtr<hkMeshTexture>,hkContainerHeapAllocator>::setSize,
// Havok/Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshMaterial.cpp)

#define HK_FORCE_INLINE __forceinline

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    HK_FORCE_INLINE static void construct(T* t, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            ::new (static_cast<void*>(t + i)) T();
        }
    }

    template <class T>
    HK_FORCE_INLINE static void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkReferencedObject: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const throw();   // slot 3

    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkMeshTexture)
class hkMeshTexture : public hkReferencedObject
{
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    HK_FORCE_INLINE hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: PC_PDB_2019 0x141f5b0e0
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n)
    {
        int cap = this->getCapacity();
        if (cap < n)
        {
            int cap2 = 2 * cap;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator().get(), this, newCap, sizeof(T));
        }
        hkArrayUtil::destruct<T>(this->m_data + n, this->m_size - n);
        hkArrayUtil::construct<T>(this->m_data + this->m_size, n - this->m_size);
        this->m_size = n;
    }
};

template void hkArray<hkRefPtr<hkMeshTexture>, hkContainerHeapAllocator>::setSize(int);
}   // namespace ns_hkArray_hkRefPtr_hkMeshTexture_hkContainerHeapAllocator_setSize_int
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f5b320
namespace ns_hkMemoryMeshMaterial_setTesselationFactor {
// Stand-in layout for hkMemoryMeshMaterial (size 128). Only the field written by
// this method is given its real name; the rest keep their offsets.
class hkMemoryMeshMaterial {
public:
    virtual void setTesselationFactor(float f);

    unsigned __int64 unk08;          //  8
    unsigned __int64 m_materialName; // 16
    unsigned __int64 unk18;          // 24
    unsigned __int64 unk20;          // 32
    unsigned __int64 unk28;          // 40
    unsigned __int64 unk30;          // 48
    unsigned __int64 unk38;          // 56
    unsigned __int64 unk40;          // 64
    unsigned __int64 unk48;          // 72
    unsigned __int64 unk50;          // 80
    unsigned __int64 unk58;          // 88
    unsigned __int64 unk60;          // 96
    unsigned __int64 unk68;          //104
    unsigned __int64 m_userData;     //112
    float m_tesselationFactor;       //120
    float m_displacementAmount;      //124
};

// src: PC_PDB_2019 0x141f5b320
void hkMemoryMeshMaterial::setTesselationFactor(float f)
{
    m_tesselationFactor = f;
}
}   // namespace ns_hkMemoryMeshMaterial_setTesselationFactor

// @f4 0x141f5b330
namespace ns_hkMeshMaterial_setTesselationFactor {
// Empty stub: returns immediately without touching any state.
void hkMeshMaterial_setTesselationFactor() {
}
}   // namespace ns_hkMeshMaterial_setTesselationFactor

// @f4 0x141f5b340
namespace ns_hkMemoryMeshMaterial_setUserData {
class hkMemoryMeshMaterial {
public:
    virtual void setUserData(unsigned __int64);
};

void hkMemoryMeshMaterial::setUserData(unsigned __int64 value)
{
    *reinterpret_cast<unsigned __int64*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x70) = value;
}
}   // namespace ns_hkMemoryMeshMaterial_setUserData

// @f4 0x141f5b350
namespace ns_hkMeshMaterial_setUserData {
// Empty stub: returns immediately without touching any state.
void hkMeshMaterial_setUserData() {
}
}   // namespace ns_hkMeshMaterial_setUserData

// @f4 0x141f5b360
namespace ns_hkRefPtr_hkMeshTexture_val {
__int64 hkRefPtr_hkMeshTexture_val(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkRefPtr_hkMeshTexture_val
