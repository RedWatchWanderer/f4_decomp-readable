// Functions of Havok/common/geometryutilities/mesh/indexedtransformset/hkIndexedTransformSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>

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

// @f4 0x141ab77c0
namespace ns_hkIndexedTransformSet_calculateMatrix {
// src: PC_PDB_2019 0x141ab77c0
// Havok/Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp

struct hkMeshBoneIndexMapping
{
    hkArray<hkInt16> m_mapping;
};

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
}   // namespace ns_hkIndexedTransformSet_calculateMatrix

// @f4 0x141ab7d10
namespace ns_hkIndexedTransformSet_ctor_hkFinishLoadedObjectFlag {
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
}   // namespace ns_hkIndexedTransformSet_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ab7d20
namespace ns_hkArrayUtil_construct_hkMatrix4f {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_construct_hkMatrix4f() {
}
}   // namespace ns_hkArrayUtil_construct_hkMatrix4f

// @f4 0x141ab7f00
namespace ns_hkIndexedTransformSet_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkIndexedTransformSet_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkIndexedTransformSet_operator_delete

// @f4 0x141ab7f60
namespace ns_hkIndexedTransformSet_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkIndexedTransformSet_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkIndexedTransformSet_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkIndexedTransformSet_scalar_deleting_dtor

// @f4 0x141ab7fc0
namespace ns_hkArrayBase_hkMatrix4f_reserve {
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

// src: PC_PDB_2019 0x141ab7fc0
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
}   // namespace ns_hkArrayBase_hkMatrix4f_reserve

// @f4 0x141ab8010
namespace ns_hkArrayBase_hkMeshBoneIndexMapping_reserveExactly {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkMeshBoneIndexMapping_reserveExactly(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace ns_hkArrayBase_hkMeshBoneIndexMapping_reserveExactly

// @f4 0x141ab8060
namespace ns_hkArrayBase_hkMatrix4f_reserveExactly {
// src: placeholder name hkArrayBase_hkMatrix4f_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_hkMatrix4f_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_hkMatrix4f_reserveExactly(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 64);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkMatrix4f_reserveExactly

// @f4 0x141ab80b0
namespace ns_hkArrayBase_hkStringPtr_reserveExactly {
// src: placeholder name hkArrayBase_hkStringPtr_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_hkStringPtr_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_hkStringPtr_reserveExactly(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkStringPtr_reserveExactly

// @f4 0x141ab8100
namespace ns_hkArrayBase_hkMatrix4f_setSize_hkIndexedTransformSet {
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

// src: PC_PDB_2019 0x141ab8100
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
}   // namespace ns_hkArrayBase_hkMatrix4f_setSize_hkIndexedTransformSet

// @f4 0x141ab81b0
namespace ns_hkArray_hkMeshBoneIndexMapping_hkContainerHeapAllocator_reserveExactly {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

struct hkMeshBoneIndexMapping
{
    hkArray<unsigned short, hkContainerHeapAllocator> m_mapping;
};

// src: PC_PDB_2019 0x141ab81b0
template <>
hkResult hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkMeshBoneIndexMapping));
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_hkMeshBoneIndexMapping_hkContainerHeapAllocator_reserveExactly

// @f4 0x141ab8200
namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_reserveExactly {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkVector4f { public: __m128 m_quad; };
class hkMatrix4f { public: hkVector4f m_col0; hkVector4f m_col1; hkVector4f m_col2; hkVector4f m_col3; };
// src: PC_PDB_2019 0x141ab8200
template <>
hkResult hkArray<hkMatrix4f, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkMatrix4f));
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_reserveExactly

// @f4 0x141ab8250
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_reserveExactly {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkStringPtr { const char* m_string; };
// src: PC_PDB_2019 0x141ab8250
template <>
hkResult hkArray<hkStringPtr, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkStringPtr));
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_reserveExactly

// @f4 0x141ab82a0
namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_setSize_hkIndexedTransformSet {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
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

// src: PC_PDB_2019 0x141ab82a0
template <>
void hkArray<Elem, LocalAlloc>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_setSize_hkIndexedTransformSet

// @f4 0x141ab8400
namespace ns_hkArrayBase_hkStringPtr_setSizeUnchecked {
// hkArrayBase_hkStringPtr_setSizeUnchecked: 142 bytes.
// Real name (PC_PDB_2019): hkArrayBase<hkStringPtr>::setSizeUnchecked
// Declaration: void hkArrayBase<hkStringPtr>::setSizeUnchecked(int n)
// Decorated: ?setSizeUnchecked@?$hkArrayBase@VhkStringPtr@@@@QEAAXH@Z
// Original source file: Havok/Common/GeometryUtilities/Mesh/IndexedTransformSet/hkIndexedTransformSet.cpp
// Tag it: // src: PC_PDB_2019 0x141ab8400   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x141ab8400` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

class hkStringPtr
{
public:
    hkStringPtr() throw();
    ~hkStringPtr() throw();
    const char* m_stringAndFlag;
};

template <typename T>
class hkArrayBase
{
public:
    void setSizeUnchecked(int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141ab8400
template <>
void hkArrayBase<hkStringPtr>::setSizeUnchecked(int n)
{
    hkStringPtr* d = m_data + n;
    for (int i = m_size - n - 1; i >= 0; --i)
        d[i].~hkStringPtr();
    int cur = m_size;
    int num = n - cur;
    hkStringPtr* p = m_data + cur;
    if (num > 0)
    {
        uint64_t i = (unsigned)num;
        do
        {
            new (p) hkStringPtr();
            ++p;
            --i;
        } while (i != 0);
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkStringPtr_setSizeUnchecked
