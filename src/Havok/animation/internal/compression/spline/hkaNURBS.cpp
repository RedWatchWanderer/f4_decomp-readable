// Functions of Havok/animation/internal/compression/spline/hkaNURBS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "havok_base.h"

// @f4 0x141fc7090
namespace ns_operator_mul_float_hkaNURBS_Point {
void hkaNURBS_Point_operator_mul(unsigned __int64, unsigned __int64, float);

unsigned __int64 operator_mul_float_hkaNURBS_Point(unsigned __int64 auiArg0, float afArg1, unsigned __int64 auiArg2)
{
	hkaNURBS_Point_operator_mul(auiArg2, auiArg0, afArg1);
	return auiArg0;
}
}   // namespace ns_operator_mul_float_hkaNURBS_Point

// @f4 0x141fc70c0
namespace ns_operator_div {
void hkaNURBS_Point_operator_div(unsigned __int64, unsigned __int64, float);

unsigned __int64 operator_div(unsigned __int64 auiArg0, float afArg1, unsigned __int64 auiArg2)
{
	hkaNURBS_Point_operator_div(auiArg2, auiArg0, afArg1);
	return auiArg0;
}
}   // namespace ns_operator_div

// @f4 0x141fc7110
namespace ns_hkMemoryAllocator_bufAlloc_hkaNURBS_Point {
typedef __m128 Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* hkMemoryAllocator_bufAlloc_hkaNURBS_Point(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* Allocator::hkMemoryAllocator_bufAlloc_hkaNURBS_Point(int& count)
{
    const int stride = sizeof(Element);
    int bytes = count * stride;
    void* buffer = AllocateBufferWithSize(bytes);
    count = bytes / stride;
    return static_cast<Element*>(buffer);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkaNURBS_Point

// @f4 0x141fc71c0
namespace ns_hkArray_int_hkContainerHeapAllocator_ctor_int {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_int_hkContainerHeapAllocator_ctor(ItemArray* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray::Allocate(*reinterpret_cast<BufferHeap*>(&hkContainerHeapAllocator_s_alloc), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_ctor_int

// @f4 0x141fc7330
namespace ns_hkArray_hkBool_hkContainerHeapAllocator_ctor_int_hkBool {
// Names and layouts of the Havok container types.  // src: PDB 1.10.155

class hkBool
{
public:
	unsigned char m_bool;
};

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* ptr, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* ptr, int numBytes);
	virtual void* bufRealloc(void* ptr, int oldNumBytes, int& reqNumBytesInOut);
	virtual void getMemoryStatistics(void* usage);
	virtual int getAllocatedSize(const void* obj, int numBytes);

	// Allocates room for reqNumInOut objects of the given type; the allocator
	// may round the byte count up, and the number of objects that fit becomes
	// the new value of reqNumInOut.
	template <typename TYPE>
	TYPE* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(TYPE);
		int elemCount = reqNumInOut * SIZE_ELEM;
		void* buffer = bufAlloc(elemCount);
		reqNumInOut = elemCount / SIZE_ELEM;
		return static_cast<TYPE*>(buffer);
	}
};

// hkContainerHeapAllocator::s_alloc, the heap allocator every hkArray of this
// kind allocates from; its first quad word is the allocator vtable.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = (int)0x80000000 };

	hkBool* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// hkArray<hkBool, hkContainerHeapAllocator>::hkArray  // src: PDB 1.10.155
//
// Builds an array of n elements, each initialized from the value the caller
// supplies, out of the heap allocator; the allocator may hand back fewer
// elements than asked for, and that number becomes the capacity.
hkArray* hkArray_hkBool_hkContainerHeapAllocator_ctor_int_hkBool(hkArray* array, int n, const hkBool* value)
{
	array->m_data = NULL;
	array->m_size = 0;
	array->m_capacityAndFlags = hkArray::DONT_DEALLOCATE_FLAG;

	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	const int size = n;
	hkBool* data = n ? allocator._bufAlloc<hkBool>(n) : NULL;
	array->m_data = data;
	array->m_size = size;
	array->m_capacityAndFlags = n ? n : hkArray::DONT_DEALLOCATE_FLAG;

	for (int i = 0; i < size; ++i)
	{
		data[i] = *value;
	}
	return array;
}
}   // namespace ns_hkArray_hkBool_hkContainerHeapAllocator_ctor_int_hkBool

// @f4 0x141fc73f0
namespace ns_hkaMatrix_float_ctor_hkaMatrix_float {
// The outcome of a library operation.  src: Havok SDK naming
struct hkResult {
    hkResult() {}

    int m_enum;
};

// The allocator the arrays use.
extern void* hkContainerHeapAllocator_s_alloc;

// Makes room for at least numElem elements of sizeElem bytes in the given array.
hkResult hkArrayUtil_reserve(void* allocator, void* array, int numElem, int sizeElem);

// A growable array of floats.  src: Havok SDK naming (hkArray)
class FloatArray {
public:
    FloatArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3FFFFFFF; }

    void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            int capacity2 = 2 * capacity;
            int newSize = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(&hkContainerHeapAllocator_s_alloc, this, newSize, sizeof(float));
        }
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    float& operator[](int i) { return m_data[i]; }
    const float& operator[](int i) const { return m_data[i]; }

    float* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// A matrix of floats with any number of rows and columns.
class FloatMatrix {
public:
    FloatMatrix(const FloatMatrix& other);

    int hkaMatrix_float_Size();

    FloatArray m_elements;
    int m_rows;
    int m_columns;
};

FloatMatrix::FloatMatrix(const FloatMatrix& other) : m_rows(other.m_rows), m_columns(other.m_columns)
{
    m_elements.setSize(hkaMatrix_float_Size());
    for (int i = 0; i < m_rows * m_columns; ++i) {
        m_elements[i] = other.m_elements[i];
    }
}
}   // namespace ns_hkaMatrix_float_ctor_hkaMatrix_float

// @f4 0x141fc74b0
namespace ns_hkaMatrix_float_ctor_int_int {
// A width x height grid of 4-byte values stored in a Havok array: the constructor sizes the array to
// width * height (reserving through hkArrayUtil::_reserve with the container allocator). Real class name unknown.
// src: Havok (hkArray<T, hkContainerHeapAllocator>).

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<T>)
template <class T>
class hkArray141fc74b0
{
public:
    hkArray141fc74b0() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

class Grid
{
public:
    Grid(int width, int height);

    hkArray141fc74b0<float> m_values;   // 00
    int m_width;                        // 10
    int m_height;                       // 14
};

Grid::Grid(int width, int height) : m_width(width), m_height(height)
{
    m_values.setSize(width * height);
}
}   // namespace ns_hkaMatrix_float_ctor_int_int

// @f4 0x141fc7530
namespace ns_hkaMatrix_float_ctor_int_int_float {
// hkaMatrix<float>::hkaMatrix(int m, int n, float val)
// src: PC_PDB_2019 0x141fc7530 (Havok/Animation/Internal/Compression/Spline/hkaNURBS.cpp); hkArray as in the Havok SDK.

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000, CAPACITY_MASK = 0x3fffffff };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, Allocator>)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int n) { this->_setSize(Allocator::get(), n); }
};

// src: PC_PDB_2019 (hkaMatrix<T>)
template <class T>
class hkaMatrix
{
public:
    hkaMatrix(int m, int n, T val);

    hkArray<T, hkContainerHeapAllocator> m_data;   // 00
    int m_m;                                       // 10
    int m_n;                                       // 14
};

// src: PC_PDB_2019 0x141fc7530
template <class T>
hkaMatrix<T>::hkaMatrix(int m, int n, T val) : m_m(m), m_n(n)
{
    int size = m * n;
    m_data.setSize(size);
    for (int i = 0; i < size; ++i)
        m_data[i] = val;
}

template hkaMatrix<float>::hkaMatrix(int m, int n, float val);
}   // namespace ns_hkaMatrix_float_ctor_int_int_float

// @f4 0x141fc7610
namespace ns_hkaSparseLSQMatrix_float_ctor {
enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct hkArrayVoid
{
    hkArrayVoid() throw() : data(0), size(0), capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void* data;
    int size;
    int capacityAndFlags;
};

struct Holder
{
    Holder(int a, int b) throw();
    hkArrayVoid arr0;
    hkArrayVoid arr1;
    hkArrayVoid arr2;
    int x;
    int y;
};

Holder::Holder(int a, int b) throw() : x(a), y(b) {}
}   // namespace ns_hkaSparseLSQMatrix_float_ctor

// @f4 0x141fc7650
namespace ns_hkArray_hkaNURBS_Point_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkaNURBS_Point_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkaNURBS_Point_hkContainerHeapAllocator_dtor

// @f4 0x141fc76c0
namespace ns_hkaMatrix_float_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkaMatrix_float_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkaMatrix_float_dtor

// @f4 0x141fc7720
namespace ns_hkaSparseLSQMatrix_float_dtor {
// Reference: FNV hkpconvexpiecestreamdataclass.cpp and matched local task-0826 array helper. This target has three dword arrays and no base/vtable finalization.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void ReturnMemory(void*,int);};extern Allocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count,capacity;void Clear(Allocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
struct Object {Array<int> first,second,third;void hkaSparseLSQMatrix_float_dtor();};
void Object::hkaSparseLSQMatrix_float_dtor(){third.Clear(hkContainerHeapAllocator_s_alloc);second.Clear(hkContainerHeapAllocator_s_alloc);first.Clear(hkContainerHeapAllocator_s_alloc);}
}   // namespace ns_hkaSparseLSQMatrix_float_dtor

// @f4 0x141fc7800
namespace ns_hkaSparseLSQMatrix_float_operator_mul {
struct FloatMatrix
{
    float* elements;
    int32_t size;
    uint32_t capacityAndFlags;
    int32_t rows;
    int32_t columns;

    int32_t hkaMatrix_float_Height() const;
    int32_t hkaMatrix_float_Width() const;
    void hkaMatrix_float_ctor_int_int_float(int32_t rowCount, int32_t columnCount, float fill);
    void hkaMatrix_float_dtor();
};

struct MatrixSolver
{
    int32_t hkaSparseLSQMatrix_float_Height() const;
    void hkaSparseLSQMatrix_float_MultiplyAdd(FloatMatrix* solution, const FloatMatrix* values, FloatMatrix* scratch);
    FloatMatrix* hkaSparseLSQMatrix_float_operator_mul(FloatMatrix* solution, const FloatMatrix* values);
};

FloatMatrix* MatrixSolver::hkaSparseLSQMatrix_float_operator_mul(FloatMatrix* solution, const FloatMatrix* values)
{
    solution->hkaMatrix_float_ctor_int_int_float(values->hkaMatrix_float_Height(), values->hkaMatrix_float_Width(), 0.0f);

    FloatMatrix scratch;
    scratch.hkaMatrix_float_ctor_int_int_float(hkaSparseLSQMatrix_float_Height(), values->hkaMatrix_float_Width(), 0.0f);
    hkaSparseLSQMatrix_float_MultiplyAdd(solution, values, &scratch);
    scratch.hkaMatrix_float_dtor();
    return solution;
}
}   // namespace ns_hkaSparseLSQMatrix_float_operator_mul

// @f4 0x141fc78a0
namespace ns_hkaMatrix_float_operator_sub {
void hkaMatrix_float_ctor_hkaMatrix_float(void*, void*, void*);
void hkaMatrix_float_operator_sub_assign(void*, void*);

void* hkaMatrix_float_operator_sub(void* apArg1, void* apArg2, void* apArg3)
{
    hkaMatrix_float_ctor_hkaMatrix_float(apArg2, apArg1, apArg3);
    hkaMatrix_float_operator_sub_assign(apArg2, apArg3);
    return apArg2;
}
}   // namespace ns_hkaMatrix_float_operator_sub

// @f4 0x141fc78e0
namespace ns_hkaMatrix_float_operator_call_hkaNURBS {
struct Object
{
    uint32_t* hkaMatrix_float_operator_call_hkaNURBS(int32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object::hkaMatrix_float_operator_call_hkaNURBS(int32_t index) const
{
    return &items[index];
}
}   // namespace ns_hkaMatrix_float_operator_call_hkaNURBS

// @f4 0x141fc78f0
namespace ns_hkaMatrix_float_operator_call_hkaNURBS_2 {
struct Matrix {
    float* data;
    char unused8[0xC];
    int stride;
};

// Returns the address of element (row, column) of the matrix's float storage.
float* hkaMatrix_float_operator_call_hkaNURBS_2(const Matrix* matrix, int row, int column)
{
    return matrix->data + (matrix->stride * row + column);
}
}   // namespace ns_hkaMatrix_float_operator_call_hkaNURBS_2

// @f4 0x141fc7910
namespace ns_hkaMatrix_float_operator_call_hkaNURBS_3 {
// Returns float `index` of the array the object points to.
float hkaMatrix_float_operator_call_hkaNURBS_3(float* const* array, int index)
{
    return (*array)[index];
}
}   // namespace ns_hkaMatrix_float_operator_call_hkaNURBS_3

// @f4 0x141fc7920
namespace ns_hkaMatrix_float_operator_call_hkaNURBS_4 {
struct Matrix {
    float* data;
    char unused8[0xC];
    int stride;
};

// Returns element (row, column) of the matrix's float storage (64-bit index arithmetic).
float hkaMatrix_float_operator_call_hkaNURBS_4(const Matrix* matrix, int row, int column)
{
    return matrix->data[static_cast<int64_t>(matrix->stride) * row + column];
}
}   // namespace ns_hkaMatrix_float_operator_call_hkaNURBS_4

// @f4 0x141fc7940
namespace ns_hkaMatrix_float_operator_sub_assign {
struct FloatMatrix {
    FloatMatrix& hkaMatrix_float_operator_sub_assign(FloatMatrix other);

    float* data;
    uint64_t unk08;
    int32_t rows;
    int32_t columns;
};

// Subtracts the other matrix element by element.
FloatMatrix& FloatMatrix::hkaMatrix_float_operator_sub_assign(FloatMatrix other) {
    for (int32_t i = 0; i < rows * columns; ++i) {
        data[i] -= other.data[i];
    }
    return *this;
}
}   // namespace ns_hkaMatrix_float_operator_sub_assign

// @f4 0x141fc7990
namespace ns_hkaNURBS_Point_default_ctor_closure {
void hkaNURBS_Point_ctor(void* object, float first, float second, float third, float fourth);

// Calls hkaNURBS_Point_ctor with all four values 0.
void hkaNURBS_Point_default_ctor_closure(void* object)
{
    hkaNURBS_Point_ctor(object, 0.0f, 0.0f, 0.0f, 0.0f);
}
}   // namespace ns_hkaNURBS_Point_default_ctor_closure

// @f4 0x141fc79b0
namespace ns_hkaCGSolver_float_CopyNegative {
float* hkaMatrix_float_operator_call_hkaNURBS(void*, int);
float hkaMatrix_float_operator_call_hkaNURBS_3(void*, int);
int hkaMatrix_float_Size(void*);  // MultiplyDwordFieldsAt14And10 (src: f4decomp symbol map)

void hkaCGSolver_float_CopyNegative(void* object, void* entry)
{
    int value;
    float* node;
    int count;
    float amount;

    value = hkaMatrix_float_Size(object);
    count = 0;
    if (0 < value)
    {
        do
        {
            node = hkaMatrix_float_operator_call_hkaNURBS(object, count);
            amount = hkaMatrix_float_operator_call_hkaNURBS_3(entry, count);
            count = count + 1;
            *node = -amount;
        } while (count < value);
    }
}
}   // namespace ns_hkaCGSolver_float_CopyNegative

// @f4 0x141fc7a40
namespace ns_hkaMatrix_float_Height {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int hkaMatrix_float_Height(const UnknownRecord* record)
{
    return record->unk10;
}
}   // namespace ns_hkaMatrix_float_Height

// @f4 0x141fc7a50
namespace ns_hkaSparseLSQMatrix_float_Height {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int hkaSparseLSQMatrix_float_Height(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_hkaSparseLSQMatrix_float_Height

// @f4 0x141fc7a60
namespace ns_hkaCGSolver_float_InnerProduct {
uint32_t MultiplyDwordFieldsAt14And10(const uint32_t* fields);

template <typename T>
class hkaMatrix
{
public:
    T operator()(int index) const;

    hkArray<T, hkContainerHeapAllocator> m_data;
    int m_m;
    int m_n;
};

template <typename T>
class hkaCGSolver
{
    static T InnerProduct(const hkaMatrix<T>& a, const hkaMatrix<T>& b);
};

// src: PC_PDB_2019 0x141fc7a60
// Sums the element-wise products of two matrices of the same shape.
template <>
float hkaCGSolver<float>::InnerProduct(const hkaMatrix<float>& a, const hkaMatrix<float>& b)
{
    int count = (int)MultiplyDwordFieldsAt14And10((const uint32_t*)&a);
    float sum = 0.0f;
    for (int index = 0; index < count; ++index)
    {
        sum += a(index) * b(index);
    }
    return sum;
}
}   // namespace ns_hkaCGSolver_float_InnerProduct

// @f4 0x141fc7ae0
namespace ns_hkaSparseLSQMatrix_float_Multiply {
struct SparseMatrix;
struct FloatMatrix;

void hkaMatrix_float_SetAll(FloatMatrix* matrix, const float& value);
void hkaSparseLSQMatrix_float_MultiplyAdd(const SparseMatrix* coefficients, FloatMatrix* result,
                  const FloatMatrix* input, FloatMatrix* intermediate);

void hkaSparseLSQMatrix_float_Multiply(const SparseMatrix* coefficients, FloatMatrix* result,
                  const FloatMatrix* input, FloatMatrix* intermediate)
{
    {
        const float zero = 0.0f;
        hkaMatrix_float_SetAll(result, zero);
    }
    return hkaSparseLSQMatrix_float_MultiplyAdd(coefficients, result, input, intermediate);
}
}   // namespace ns_hkaSparseLSQMatrix_float_Multiply

// @f4 0x141fc7b40
namespace ns_hkaSparseLSQMatrix_float_MultiplyAdd {
struct hkaMatrix
{
};

struct SparseMatrix
{
    float* val;
    int m_valSize;
    uint8_t padc[0x4];
    int* row;
    int m_rowSize;
    uint8_t pad1c[0x4];
    int* col;

    void hkaSparseLSQMatrix_float_MultiplyAdd(hkaMatrix& b, const hkaMatrix& x, hkaMatrix& scratch) const;
};

float* hkaMatrix_float_operator_call_hkaNURBS_2(hkaMatrix*, int, int);
float hkaMatrix_float_operator_call_hkaNURBS_4(const hkaMatrix*, int, int);
void hkaMatrix_float_SetAll(hkaMatrix*, const float&);
int hkaMatrix_float_Width(const hkaMatrix*);

void SparseMatrix::hkaSparseLSQMatrix_float_MultiplyAdd(hkaMatrix& b, const hkaMatrix& x, hkaMatrix& scratch) const
{
    hkaMatrix_float_SetAll(&scratch, 0.0f);
    int i = 0;
    int w = hkaMatrix_float_Width(&b);
    if (w > 0) {
        int n = m_valSize;
        do {
            int j = 0;
            if (n > 0) {
                do {
                    float* pb = hkaMatrix_float_operator_call_hkaNURBS_2(&scratch, row[j], i);
                    float xv = hkaMatrix_float_operator_call_hkaNURBS_4(&x, col[j], i);
                    *pb += xv * val[j];
                    j++;
                    n = m_valSize;
                } while (j < n);
            }
            i++;
            w = hkaMatrix_float_Width(&b);
        } while (i < w);
    }
    i = 0;
    w = hkaMatrix_float_Width(&b);
    if (w > 0) {
        int n = m_valSize;
        do {
            int j = 0;
            if (n > 0) {
                do {
                    float* pb = hkaMatrix_float_operator_call_hkaNURBS_2(&b, col[j], i);
                    float* px = hkaMatrix_float_operator_call_hkaNURBS_2(&scratch, row[j], i);
                    *pb += val[j] * *px;
                    j++;
                    n = m_valSize;
                } while (j < n);
            }
            i++;
            w = hkaMatrix_float_Width(&b);
        } while (i < w);
    }
}
}   // namespace ns_hkaSparseLSQMatrix_float_MultiplyAdd

// @f4 0x141fc7c90
namespace ns_hkaCGSolver_float_Negate {
unsigned int MultiplyDwordFieldsAt14And10(const unsigned int* fields);

float* hkaMatrix_float_operator_call_hkaNURBS(void* self, uint32_t index);

void hkaCGSolver_float_Negate(void* self)
{
    int count = (int)MultiplyDwordFieldsAt14And10((const unsigned int*)self);
    for (int i = 0; i < count; ++i)
    {
        float* src = hkaMatrix_float_operator_call_hkaNURBS(self, i);
        float* dst = hkaMatrix_float_operator_call_hkaNURBS(self, i);
        *dst = -*src;
    }
}
}   // namespace ns_hkaCGSolver_float_Negate

// @f4 0x141fc7d10
namespace ns_hkaCGSolver_float_ScaleAdd_hkaMatrix_float_float_hkaMatrix_float {
struct FloatMatrix
{
    float* data;
    uint64_t unk08;
    int32_t rows;
    int32_t columns;

    int32_t hkaMatrix_float_Size() const;
    float& hkaMatrix_float_operator_call_hkaNURBS(int32_t index);
    float hkaMatrix_float_operator_call_hkaNURBS_3(int32_t index) const;

    void hkaCGSolver_float_ScaleAdd_hkaMatrix_float_float_hkaMatrix_float(const float& scale, const FloatMatrix& other);
};

// Adds other * scale to every element.
void FloatMatrix::hkaCGSolver_float_ScaleAdd_hkaMatrix_float_float_hkaMatrix_float(const float& scale, const FloatMatrix& other)
{
    int32_t count = hkaMatrix_float_Size();
    for (int32_t i = 0; i < count; ++i)
    {
        float& element = hkaMatrix_float_operator_call_hkaNURBS(i);
        element += other.hkaMatrix_float_operator_call_hkaNURBS_3(i) * scale;
    }
}
}   // namespace ns_hkaCGSolver_float_ScaleAdd_hkaMatrix_float_float_hkaMatrix_float

// @f4 0x141fc7d90
namespace ns_hkaCGSolver_float_ScaleAdd_hkaMatrix_float_hkaMatrix_float_float_hkaMatrix_float {
__int64 hkaMatrix_float_operator_call_hkaNURBS(__int64, int);
float hkaMatrix_float_operator_call_hkaNURBS_3(__int64, int);
int hkaMatrix_float_Size(__int64);
static __forceinline void Help_1(float& v1063, float& v1062, __int64& v1012, float& v1071, __int64& v1061, unsigned int& v1060, unsigned int& v1027, float& v1077)
{
    v1063 = (float)(v1062 * (float)*(float*)((char*)(v1012)));
    v1071 = (float)hkaMatrix_float_operator_call_hkaNURBS_3((__int64)(v1061), (int)((int)(v1060)));
    v1027 = (unsigned int)(v1027 + (unsigned int)1);
    v1077 = (float)(v1063 + v1071);
}

void hkaCGSolver_float_ScaleAdd_hkaMatrix_float_hkaMatrix_float_float_hkaMatrix_float(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    unsigned int v1018;
    unsigned int v1027;
    unsigned int v1028;
    unsigned int v1029;
    __int64 v1030;
    __int64 v1035;
    unsigned int v1044;
    __int64 v1045;
    __int64 v1046;
    float v1054;
    unsigned int v1060;
    __int64 v1061;
    float v1062;
    float v1063;
    float v1071;
    float v1077;
    v1009 = (__int64)((__int64)(a0));
    v1010 = (__int64)((__int64)(a1));
    v1011 = (__int64)((__int64)(a3));
    v1012 = (__int64)((__int64)(a2));
    v1018 = (int)hkaMatrix_float_Size((__int64)(v1010));
    v1013 = (__int64)((__int64)(a1));

    v1027 = (unsigned int)((unsigned int)0);
    v1028 = (unsigned int)(v1018);
    if ((int)(v1018) > (int)0) {
        do {
            v1029 = (unsigned int)(v1027);
            v1030 = (__int64)(v1009);
            v1035 = (__int64)hkaMatrix_float_operator_call_hkaNURBS((__int64)(v1030), (int)((int)(v1029)));
            v1044 = (unsigned int)(v1027);
            v1045 = (__int64)(v1011);
            v1046 = (__int64)(v1035);
            v1054 = (float)hkaMatrix_float_operator_call_hkaNURBS_3((__int64)(v1045), (int)((int)(v1044)));
            v1060 = (unsigned int)(v1027);
            v1061 = (__int64)(v1013);
            v1062 = (float)(v1054);
            Help_1(v1063, v1062, v1012, v1071, v1061, v1060, v1027, v1077);
            *(float*)((char*)(v1046)) = (float)(v1077);
        } while ((int)(v1027) < (int)(v1028));
    }
    return;
}
}   // namespace ns_hkaCGSolver_float_ScaleAdd_hkaMatrix_float_hkaMatrix_float_float_hkaMatrix_float

// @f4 0x141fc7f10
namespace ns_hkaMatrix_float_SetAll {
// Fixed-size float matrix in the NURBS solver; every element is set to one value.
// src: PDB 1.10.155
template <typename T>
class hkaMatrix
{
public:
    T* m_data;  // 0x00 elements
    int m_size; // 0x08
    int m_capacity; // 0x0c
    int m_n;    // 0x10
    int m_m;    // 0x14

    void SetAll(const T* v); // src: PDB 1.10.155
};

// hkaMatrix<float>::SetAll  // src: PDB 1.10.155
template <>
void hkaMatrix<float>::SetAll(const float* v)
{
    int count = this->m_m * this->m_n;
    for (__int64 i = 0; i < count; i++)
        this->m_data[i] = *v;
}

template class hkaMatrix<float>;
}   // namespace ns_hkaMatrix_float_SetAll

// @f4 0x141fc7fa0
namespace ns_hkaMatrix_float_Size {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t MultiplyDwordFieldsAt14And10(const uint32_t* fields) {
    return fields[5] * fields[4];
}
}   // namespace ns_hkaMatrix_float_Size

// @f4 0x141fc7fb0
namespace ns_hkaCGSolver_float_Solve {
// src: PC_PDB_2019 0x141fc7fb0
// src: fnv_decomp (src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderprogramcreatorhlsl.cpp, SolveMatrixColumns; names and structure only)
// ref: Ghidra decompile of the Havok 2014 prebuilt hkaNURBS (release)


template <typename T>
class hkaMatrix
{
public:
    hkaMatrix(int m, int n) throw();
    ~hkaMatrix() throw();
    T& operator()(int i, int j) throw();
    T operator()(int i, int j) const throw();
    T& operator()(int i) throw();
    int hkaMatrix_float_Height() const throw();
    int Width() const throw();

    char m_data[16];
    int m_m;
    int m_n;
};

template <typename T>
class hkaSparseLSQMatrix
{
public:
    char val[16];
    char row[16];
    char col[16];
    int m_m;
    int m_n;
};

template <typename T>
class hkaCGSolver
{
public:
    static hkBool Solve(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& X, const hkaMatrix<T>& B, int maxiter, T tol) throw();

private:
    static hkBool SolveOneColumn(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& x, const hkaMatrix<T>& b, int maxiter, T tol) throw();
};

template <>
hkBool hkaCGSolver<float>::Solve(const hkaSparseLSQMatrix<float>& A, hkaMatrix<float>& X, const hkaMatrix<float>& B, int maxiter, float tol)
{
    hkaMatrix<float> x(X.hkaMatrix_float_Height(), 1);
    hkaMatrix<float> b(B.hkaMatrix_float_Height(), 1);
    for (int col = 0; col < X.Width(); col++)
    {
        int row;
        for (row = 0; row < X.hkaMatrix_float_Height(); row++)
        {
            x(row) = X(row, col);
            float fValue = B(row, col);
            b(row) = fValue;
        }
        if (!SolveOneColumn(A, x, b, maxiter, tol))
            return hkBool(false);
        for (row = 0; row < X.hkaMatrix_float_Height(); row++)
            X(row, col) = x(row);
    }
    return hkBool(true);
}
}   // namespace ns_hkaCGSolver_float_Solve
