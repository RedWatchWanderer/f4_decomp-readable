// Functions of Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ab6db0
namespace ns_hkIndexedTransformSet_setMatrices {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <class T>
class hkArrayBase {
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkString {
public:
    static void memCpy16(void* dst, const void* src, int numQuads) {
        __m128* d = static_cast<__m128*>(dst);
        const __m128* s = static_cast<const __m128*>(src);
        while (numQuads--) {
            *d++ = *s++;
        }
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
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

// @f4 0x141ab6df0
namespace ns_hkIndexedTransformSet_setInverseMatrices {
struct hkVector4f
{
    __m128 v;
};

struct hkMatrix4f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    char pad[8];
};

class hkIndexedTransformSet : public hkReferencedObject
{
public:
    void setInverseMatrices(int startIndex, const hkMatrix4f* matrices, int numMatrices);

    hkMatrix4f* m_matrices;             // 0x10
    int m_matricesSize;
    int m_matricesCapacity;
    hkMatrix4f* m_inverseMatrices;      // 0x20
    int m_inverseMatricesSize;          // 0x28
    int m_inverseMatricesCapacity;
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
    if (m_inverseMatricesSize > 0 && numMatrices > 0)
    {
        hkVector4f* dst = (hkVector4f*)(m_inverseMatrices + startIndex);
        memCpy16(dst, (const hkVector4f*)matrices, (int)(numMatrices * (sizeof(hkMatrix4f) / sizeof(hkVector4f))));
    }
}
}   // namespace ns_hkIndexedTransformSet_setInverseMatrices

// @f4 0x141ab6e40
namespace ns_hkIndexedTransformSet_getMatrices {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <class T>
class hkArrayBase {
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator {};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
};

class hkString {
public:
    static void memCpy16(void* dst, const void* src, int numQuads) {
        __m128* d = static_cast<__m128*>(dst);
        const __m128* s = static_cast<const __m128*>(src);
        while (numQuads--) {
            *d++ = *s++;
        }
    }
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;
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

// @f4 0x141ab6e80
namespace ns_hkIndexedTransformSet_getInverseMatrices {
class hkVector4f
{
public:
	hkVector4f& operator=(const hkVector4f& v)
	{
		m_quad = v.m_quad;
		return *this;
	}

	__m128 m_quad;
};

// g_vectorfConstants[HK_QUADREAL_1000 .. HK_QUADREAL_0001]
extern const hkVector4f g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_30_m128_f32_0;
extern const hkVector4f g_vectorfConstants_31_m128_f32_0;
extern const hkVector4f g_vectorfConstants_32_m128_f32_0;

class hkMatrix4f
{
public:
	void setIdentity()
	{
		m_col0 = g_vectorfConstants_29_m128_f32_0;
		m_col1 = g_vectorfConstants_30_m128_f32_0;
		m_col2 = g_vectorfConstants_31_m128_f32_0;
		m_col3 = g_vectorfConstants_32_m128_f32_0;
	}

	hkVector4f m_col0;
	hkVector4f m_col1;
	hkVector4f m_col2;
	hkVector4f m_col3;
};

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

// @f4 0x141ab6f20
namespace ns_hkIndexedTransformSet_calculateMatrices_hkArray_hkMatrix4f_hkContainerHeapAllocator {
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
}   // namespace ns_hkIndexedTransformSet_calculateMatrices_hkArray_hkMatrix4f_hkContainerHeapAllocator
