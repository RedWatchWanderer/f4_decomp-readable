// Functions of Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "types/hkMeshBoneIndexMapping.h"

// @f4 0x141ab6db0  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.cpp:100
namespace ns_hkIndexedTransformSet_setMatrices {





class hkString {
public:
    static void memCpy16(void* dst, const void* src, int numQuads) {
        __m128* d = static_cast<__m128*>(dst);
        const __m128* s = static_cast<const __m128*>(src);
        for (; numQuads != 0; --numQuads) {
            *d++ = *s++;
        }
    }
};


class hkIndexedTransformSet : public hkReferencedObject {
public:
    void setMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices);
    void getMatrices(int startIndex, hkMatrix4f* matrices, int numMatrices) const;

    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_matrices;
};

// src: PC_PDB_2019 0x141ab6db0
void hkIndexedTransformSet::setMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices) {
    if (numMatrices > 0) {
        hkString::memCpy16(&m_matrices[startIndex], matrices, numMatrices * (sizeof(hkMatrix4f) / 16));
    }
}
}   // namespace ns_hkIndexedTransformSet_setMatrices

// @f4 0x141ab6df0  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.cpp:247
namespace ns_hkIndexedTransformSet_setInverseMatrices {
struct hkVector4f
{
    __m128 v;
};



class hkIndexedTransformSet : public hkReferencedObject
{
public:
    void setInverseMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices);

    hkMatrix4f* m_matrices;             // 0x10
    int m_matrices_m_size;
    int m_matrices_m_capacityAndFlags;
    hkMatrix4f* m_inverseMatrices;      // 0x20
    int m_inverseMatrices_m_size;          // 0x28
    int m_inverseMatrices_m_capacityAndFlags;
};

inline void memCpy16(hkVector4f* dst, const hkVector4f* src, int numQuads)
{
    if (numQuads != 0)
    {
        do
        {
            dst->v = src->v;
            ++dst;
            ++src;
            --numQuads;
        } while (numQuads != 0);
    }
}

// src: PC_PDB_2019 0x141ab6df0
void hkIndexedTransformSet::setInverseMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices)
{
    if (m_inverseMatrices_m_size > 0 && numMatrices > 0)
    {
        hkVector4f* dst = (hkVector4f*)(m_inverseMatrices + startIndex);
        memCpy16(dst, (const hkVector4f*)matrices, (int)(numMatrices * (sizeof(hkMatrix4f) / sizeof(hkVector4f))));
    }
}
}   // namespace ns_hkIndexedTransformSet_setInverseMatrices

// @f4 0x141ab6e40  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.cpp:214
namespace ns_hkIndexedTransformSet_getMatrices {





class hkString {
public:
    static void memCpy16(void* dst, const void* src, int numQuads) {
        __m128* d = static_cast<__m128*>(dst);
        const __m128* s = static_cast<const __m128*>(src);
        for (; numQuads != 0; --numQuads) {
            *d++ = *s++;
        }
    }
};


class hkIndexedTransformSet : public hkReferencedObject {
public:
    void setMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices);
    void getMatrices(int startIndex, hkMatrix4f* matrices, int numMatrices) const;

    hkArray<hkMatrix4f, hkContainerHeapAllocator> m_matrices;
};

// src: PC_PDB_2019 0x141ab6e40
void hkIndexedTransformSet::getMatrices(int startIndex, hkMatrix4f* matrices, int numMatrices) const {
    if (numMatrices > 0) {
        hkString::memCpy16(matrices, &m_matrices[startIndex], numMatrices * (sizeof(hkMatrix4f) / 16));
    }
}
}   // namespace ns_hkIndexedTransformSet_getMatrices

// @f4 0x141ab6e80  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.cpp:226
namespace ns_hkIndexedTransformSet_getInverseMatrices {

// g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0001]
extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;
extern const hkVector4f g_vectorfConstants_32_m128_f32_0;


template <class T>
class hkArrayMatrices
{
public:
	int getSize() const { return m_size; }
	const T& operator[](int i) const { return m_data[i]; }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkString
{
public:
	static void memCpy16(void* dst, const void* src, int numQuads)
	{
		const hkVector4f* srcQuad = reinterpret_cast<const hkVector4f*>(src);
		hkVector4f* dstQuad = reinterpret_cast<hkVector4f*>(dst);
		for (; numQuads != 0; numQuads--)
		{
			*dstQuad = *srcQuad;
			dstQuad++;
			srcQuad++;
		}
	}
};

class hkIndexedTransformSet
{
public:
	void getInverseMatrices(int startIndex, hkMatrix4f* matrices, int numMatrices) const;

	char pad000[0x10];
	hkArrayMatrices<hkMatrix4f> m_matrices;
	hkArrayMatrices<hkMatrix4f> m_inverseMatrices;
};

// src: PC_PDB_2019 0x141ab6e80
void hkIndexedTransformSet::getInverseMatrices(int startIndex, hkMatrix4f* matrices, int numMatrices) const
{
	if (m_inverseMatrices.getSize() > 0)
	{
		if (numMatrices > 0)
			hkString::memCpy16(matrices, &m_inverseMatrices[startIndex], static_cast<int>(numMatrices * (sizeof(hkMatrix4f) / 16)));
	}
	else
	{
		for (int i = 0; i < numMatrices; i++)
			matrices[i].setIdentity();
	}
}
}   // namespace ns_hkIndexedTransformSet_getInverseMatrices

// @f4 0x141ab6f20  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.cpp:111
namespace ns_hkIndexedTransformSet_calculateMatrices {
class hkIndexedTransformSet : public hkReferencedObject {
  hkArray<hkMatrix4f> m_matrices;
  hkArray<hkMatrix4f> m_inverseMatrices;

public:
  void calculateMatrices(hkArray<hkMatrix4f> &matricesOut) const;
};
// src: PC_PDB_2019 0x141ab6f20
void hkIndexedTransformSet::calculateMatrices(
    hkArray<hkMatrix4f> &matricesOut) const {
  const int n = m_matrices.getSize();
  matricesOut.setSize(n);
  const hkMatrix4f *matrices = m_matrices.begin();
  if (m_inverseMatrices.getSize() > 0) {
    const hkMatrix4f *inverse = m_inverseMatrices.begin();
    for (int i = 0; i < n; ++i)
      matricesOut[i].setMul(matrices[i], inverse[i]);
  } else {
    hkString::memCpy16(matricesOut.begin(), matrices,
                       int(sizeof(hkMatrix4f) / 16 * n));
  }
}
}   // namespace ns_hkIndexedTransformSet_calculateMatrices

// @f4 0x141ab77c0  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.cpp:183
// src: PC_PDB_2019 0x141ab77c0
// Havok/Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp


class hkIndexedTransformSet : public hkReferencedObject
{
public:
    void calculateMatrix(int index, hkMatrix4f& matrixOut) const;

    hkArray<hkMatrix4f> m_matrices;
    hkArray<hkMatrix4f> m_inverseMatrices;
    hkArray<hkInt16> m_matricesOrder;
    hkArray<hkStringPtr> m_matricesNames;
    hkArray<hkMeshBoneIndexMapping> m_indexMappings;
    hkBool m_allMatricesAreAffine;
};

void hkIndexedTransformSet::calculateMatrix(int index, hkMatrix4f& matrixOut) const
{
    const hkMatrix4f* matrices = m_matrices.begin();
    if (m_inverseMatrices.getSize() > 0)
    {
        matrixOut.setMul(matrices[index], m_inverseMatrices[index]);
    }
    else
    {
        matrixOut = matrices[index];
    }
}

// @f4 0x141ab7d10  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.cpp:32
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkIndexedTransformSet_vftable[];

Object* hkIndexedTransformSet_ctor(Object* apArg1)
{
    apArg1->m0 = hkIndexedTransformSet_vftable;
    return apArg1;
}

// @f4 0x141ab7d20  Havok/common/base/container/array/hkArrayUtil.inl:10
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_construct_hkMatrix4f() {
}

// @f4 0x141ab7f00  Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet.h:96
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkIndexedTransformSet_operator_delete(GameObject* object, uint64_t nbytes)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)nbytes);
}

// @f4 0x141ab7f60
namespace ns_hkIndexedTransformSet_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkIndexedTransformSet_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkIndexedTransformSet_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkIndexedTransformSet_scalar_deleting_dtor

// @f4 0x141ab7fc0  Havok/common/base/container/array/hkarray.inl:76
template hkResult hkArrayBase<hkMatrix4f>::_reserve(hkMemoryAllocator&, int);

// @f4 0x141ab8010  Havok/common/base/container/array/hkarray.inl:65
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

LocalHashSlot* hkArrayBase_hkMeshBoneIndexMapping_reserveExactly(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int capacity)
{
    const int count = table->m_capacityAndFlags & 0x3FFFFFFF;
    if (count < capacity)
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, capacity, 0x10);
    else
        slot->m_enum = 0;
    return slot;
}

// @f4 0x141ab8060  Havok/common/base/container/array/hkarray.inl:65
template hkResult hkArrayBase<hkMatrix4f>::_reserveExactly(hkMemoryAllocator&, int);

// @f4 0x141ab80b0  Havok/common/base/container/array/hkarray.inl:65
template hkResult hkArrayBase<hkStringPtr>::_reserveExactly(hkMemoryAllocator&, int);

// @f4 0x141ab8100  Havok/common/base/container/array/hkarray.inl:310
template void hkArrayBase<hkMatrix4f>::_setSize(hkMemoryAllocator&, int);

// @f4 0x141ab81b0  Havok/common/base/container/array/hkarray.h:347
template hkResult hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::reserveExactly(int);

// @f4 0x141ab8200  Havok/common/base/container/array/hkarray.h:347
template hkResult hkArray<hkMatrix4f, hkContainerHeapAllocator>::reserveExactly(int);

// @f4 0x141ab8250  Havok/common/base/container/array/hkarray.h:347
template hkResult hkArray<hkStringPtr, hkContainerHeapAllocator>::reserveExactly(int);

// @f4 0x141ab82a0  Havok/common/base/container/array/hkarray.h:348
template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::setSize(int);

// @f4 0x141ab8400  Havok/common/base/container/array/hkarray.inl:342
namespace ns_hkArrayBase_hkStringPtr_setSizeUnchecked {
class hkStringPtr
{
public:
    hkStringPtr() throw();
    ~hkStringPtr() throw();
    const char* m_stringAndFlag;
};
}   // namespace ns_hkArrayBase_hkStringPtr_setSizeUnchecked
template void hkArrayBase<ns_hkArrayBase_hkStringPtr_setSizeUnchecked::hkStringPtr>::setSizeUnchecked(int);
