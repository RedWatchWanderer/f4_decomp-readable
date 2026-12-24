// Functions of Havok/physics/physics/collide/shape/composite/heightfield/compressed/hknpCompressedHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstddef>

// @f4 0x1414fea90
namespace ns_hknpCompressedHeightFieldShape_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hknpShape
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag) throw();
    virtual ~hknpShape();
    uint16_t m_memSizeAndFlags;     // 0x08
    int16_t m_referenceCount;       // 0x0a
    char pad0c[4];
    uint16_t m_flags;               // 0x10
    char pad12[0x40 - 0x12];
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag) throw()
        : hknpShape(flag)
    {
        if (flag.m_finishing)
            m_flags |= 4;
    }
    virtual ~hknpCompositeShape();
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    hknpHeightFieldShape(hkFinishLoadedObjectFlag flag) throw()
        : hknpCompositeShape(flag)
    {
    }
    virtual ~hknpHeightFieldShape();
    char padh[0xf0 - 0x40];
};

class hknpCompressedHeightFieldShape : public hknpHeightFieldShape
{
public:
    hknpCompressedHeightFieldShape(hkFinishLoadedObjectFlag f) throw();
    virtual ~hknpCompressedHeightFieldShape();
    char padc[0x120 - 0xf0];
};

// src: PC_PDB_2019 0x1414fea90
hknpCompressedHeightFieldShape::hknpCompressedHeightFieldShape(hkFinishLoadedObjectFlag f) throw()
    : hknpHeightFieldShape(f)
{
}
}   // namespace ns_hknpCompressedHeightFieldShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414fead0
namespace ns_hknpCompressedHeightFieldShape_calcSize {
struct Obj
{
    int hknpCompressedHeightFieldShape_calcSize();
};

int Obj::hknpCompressedHeightFieldShape_calcSize()
{
    return 0x120;
}
}   // namespace ns_hknpCompressedHeightFieldShape_calcSize

// @f4 0x1414feae0
namespace ns_hknpCompressedHeightFieldShape_getHeightAt {
// Minimal view of the compressed height-field shape: only the fields read here.
typedef struct {
    char pad0[0xa0];
    int m_numColumns;                 // 0xa0
    int m_numRows;                    // 0xa4
    char pad1[0xf0 - 0xa8];
    const uint16_t* m_heights;        // 0xf0
    char pad2[0x114 - 0xf8];
    float m_offset;                   // 0x114
    float m_scale;                    // 0x118
} HeightFieldShapeView;

// src: PC_PDB_2019 0x1414feae0
float hknpCompressedHeightFieldShape_getHeightAt(
    const HeightFieldShapeView* self, int x, int z)
{
    int numColumns = self->m_numColumns;

    if (x < 0) x = 0;
    else if (x > numColumns) x = numColumns;

    int numRows = self->m_numRows;
    if (z < 0) z = 0;
    else if (z > numRows) z = numRows;

    int64_t index = ((int64_t)numColumns + 1) * (int64_t)z + (int64_t)x;
    uint16_t h = self->m_heights[index];
    return (float)h * self->m_scale + self->m_offset;
}
}   // namespace ns_hknpCompressedHeightFieldShape_getHeightAt

// @f4 0x1414feb50
namespace ns_hknpCompressedHeightFieldShape_getShapeTagAt {
// src: PC_PDB_2019 0x1414feb50

namespace hkMath
{
    // Keeps value inside [min, max].
    template <typename T>
    inline T clamp(T value, T min, T max)
    {
        return (value < min) ? min : ((value > max) ? max : value);
    }
}

// The compressed height field, as much of it as the tag lookup reads.
struct hknpCompressedHeightFieldShape
{
    char            m_pad00[0xa0];  // +0x00
    int             m_numColumns;   // +0xa0
    int             m_numRows;      // +0xa4
    char            m_padA8[0x58];  // +0xa8
    unsigned short* m_shapeTags;    // +0x100
    unsigned int    m_numShapeTags; // +0x108
};

// Shape tag of the cell at the given column and row, clamped to the grid.
unsigned short hknpCompressedHeightFieldShape_getShapeTagAt(
    const hknpCompressedHeightFieldShape* shape, int x, int y)
{
    if (shape->m_numShapeTags == 0)
        return 0xffff;

    const int ix = hkMath::clamp(x, 0, shape->m_numColumns);
    const int iy = hkMath::clamp(y, 0, shape->m_numRows);

    return shape->m_shapeTags[ix + (shape->m_numColumns + 1) * iy];
}
}   // namespace ns_hknpCompressedHeightFieldShape_getShapeTagAt

// @f4 0x1414febb0
namespace ns_hkMemoryAllocator_bufAlloc_unsigned_short {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int& n);
};

unsigned short* hkMemoryAllocator_bufAlloc_unsigned_short(hkMemoryAllocator* object, int& reqNumInOut)
{
    int n = reqNumInOut + reqNumInOut;
    void* result = object->unknown018(n);
    reqNumInOut = n / 2;
    return (unsigned short*)result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_unsigned_short

// @f4 0x1414fec60
namespace ns_hknpCompositeShape_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1414fec60

// Passed by value to the constructors of Havok objects that are being read
// from a file, so a constructor can tell loading from ordinary construction.
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void getClassType();

    unsigned int m_referenceCount;    // 0x08
    unsigned int m_memSizeAndFlags;   // 0x0c
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(hkFinishLoadedObjectFlag flag);

    unsigned short m_flags;           // 0x10
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpCompositeShape(hkFinishLoadedObjectFlag flag);

    unsigned char m_padding[0x30];    // up to m_edgeWeldingMap at 0x30
};

hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag)
{
    // A loaded composite shape keeps its composite marker.
    if (flag.m_finishing)
        m_flags |= 4;
}
}   // namespace ns_hknpCompositeShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414fec90
namespace ns_hknpHeightFieldShape_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1414fec90

class hkFinishLoadedObjectFlag { public: uint32_t value; };
class hknpShape {
public:
    virtual void shapeVtableAnchor();
    void* vtable;
    uint16_t flags;
    hknpShape(hkFinishLoadedObjectFlag flag);
};

class hknpCompositeShape : public hknpShape {
public:
    virtual void compositeVtableAnchor();
    inline hknpCompositeShape(hkFinishLoadedObjectFlag flag);
};

class hknpHeightFieldShape : public hknpCompositeShape {
public:
    virtual void heightFieldVtableAnchor();
    hknpHeightFieldShape(hkFinishLoadedObjectFlag flag);
};

inline hknpCompositeShape::hknpCompositeShape(hkFinishLoadedObjectFlag flag)
    : hknpShape(flag) {
    if (flag.value) flags |= 4;
}

hknpHeightFieldShape::hknpHeightFieldShape(hkFinishLoadedObjectFlag flag)
    : hknpCompositeShape(flag) {
}
}   // namespace ns_hknpHeightFieldShape_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414fece0
namespace ns_hknpCompressedHeightFieldShape_dtor {
struct Allocator {
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void vf2() {}
    virtual void vf3() {}
    virtual void Free(void* ptr, int size) {}
};

extern void* hkContainerHeapAllocator_s_alloc;
void hknpSparseCompactMap_unsigned_short_dtor(void*);
void hknpMinMaxQuadTree_dtor(void*);
void hknpShape_dtor(void*);

struct Array {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    ~Array() throw() {
        size = 0;
        if (capacityAndFlags >= 0) {
            ((Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
        data = 0;
        capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Object {
    uint8_t pad0[0x30];
    unsigned char m30;
    uint8_t pad31[0x7f];
    unsigned char mb0;
    uint8_t padb1[0x3f];
    Array mf0;
    Array m100;
};

void hknpCompressedHeightFieldShape_dtor(Object* apArg1)
{
    apArg1->m100.~Array();
    apArg1->mf0.~Array();
    hknpMinMaxQuadTree_dtor(&apArg1->mb0);
    hknpSparseCompactMap_unsigned_short_dtor(&apArg1->m30);
    hknpShape_dtor(apArg1);
}
}   // namespace ns_hknpCompressedHeightFieldShape_dtor

// @f4 0x1414feda0
namespace ns_hknpCompressedHeightFieldShape_operator_delete {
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

void hknpCompressedHeightFieldShape_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpCompressedHeightFieldShape_operator_delete

// @f4 0x1414fedf0
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_operator_assign {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x1414fedf0
template <>
hkArray<unsigned short, hkContainerHeapAllocator>&
hkArray<unsigned short, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < a.m_size)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator::get();
        if (m_capacityAndFlags >= 0)
            allocator.bufFree(m_data, capacity * static_cast<int>(sizeof(unsigned short)));

        int numBytes = a.m_size * static_cast<int>(sizeof(unsigned short));
        m_data = static_cast<unsigned short*>(allocator.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(unsigned short));
    }

    const int count = a.m_size;
    m_size = count;
    unsigned short* dest = m_data;
    const unsigned short* source = a.m_data;
    for (int i = 0; i < count; ++i)
        dest[i] = source[i];
    return *this;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_operator_assign

// @f4 0x1414feec0
namespace ns_hknpCompressedHeightFieldShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpCompressedHeightFieldShape_dtor(void* self);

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
    hknpCompressedHeightFieldShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x120 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCompressedHeightFieldShape_scalar_deleting_dtor

// @f4 0x1414fef20
namespace ns_hkArrayBase_unsigned_short_setSize_hknpCompressedHeightFieldShape {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1414fef20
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
}   // namespace ns_hkArrayBase_unsigned_short_setSize_hknpCompressedHeightFieldShape

// @f4 0x1414fefd0
namespace ns_hkArrayBase_unsigned_short_copyFromArray {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1414fefd0
template <>
hkArrayBase<unsigned short>& hkArrayBase<unsigned short>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<unsigned short>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<unsigned short>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<unsigned short>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_unsigned_short_copyFromArray

// @f4 0x1414ff0a0
namespace ns_hknpCompressedHeightFieldShape_getQuadInfoAt {
class hknpCompressedHeightFieldShape {
public:
    void getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkBool32* flipOut) const;

    __forceinline int index(int x, int z) const
    {
        int cx = hkMath::clamp(x, 0, m_numX);
        int cz = hkMath::clamp(z, 0, m_numZ);
        return cz * (m_numX + 1) + cx;
    }

    __forceinline float toFloat(hkUint16 h) const
    {
        return float(h) * m_scale + m_offset;
    }

    char m_pad0[0xa0];
    int m_numX;
    int m_numZ;
    char m_pad1[0x48];
    hkArray<hkUint16> m_heights;
    hkArray<hkUint16> m_shapeTags;
    hkBool m_triangleFlip;
    float m_offset;
    float m_scale;
};

// src: PC_PDB_2019 0x1414ff0a0
void hknpCompressedHeightFieldShape::getQuadInfoAt(int x, int z, hkVector4f* heightsOut, hkUint16* infoOut, hkBool32* flipOut) const
{
    *flipOut = m_triangleFlip;
    if (m_shapeTags.isEmpty()) {
        *infoOut = 0xffff;
    } else {
        *infoOut = m_shapeTags[index(x, z)];
    }
    const int x1 = x + 1;
    const int z1 = z + 1;
    hkUint16 h11 = m_heights[index(x1, z1)];
    hkUint16 h01 = m_heights[index(x, z + 1)];
    hkUint16 h10 = m_heights[index(x + 1, z)];
    hkUint16 h00 = m_heights[index(x, z)];
    heightsOut->set(toFloat(h00), toFloat(h10), toFloat(h01), toFloat(h11));
}
}   // namespace ns_hknpCompressedHeightFieldShape_getQuadInfoAt

// @f4 0x1414ff2d0
namespace ns_hknpCompressedHeightFieldShape_getType {
struct Obj
{
    int hknpCompressedHeightFieldShape_getType();
};

int Obj::hknpCompressedHeightFieldShape_getType()
{
    return 0xa;
}
}   // namespace ns_hknpCompressedHeightFieldShape_getType

// @f4 0x1414ff2e0
namespace ns_hkArrayBase_unsigned_short_isEmpty {
// src: reasoned layout: a count at +8
struct Counted {
    void* unk00;  // 00
    int count;    // 08
};

// src: reasoned; writes whether the count is zero to *result and returns result. Name unknown.
bool* hkArrayBase_unsigned_short_isEmpty(const Counted* object, bool* result)
{
    *result = object->count == 0;
    return result;
}
}   // namespace ns_hkArrayBase_unsigned_short_isEmpty

// @f4 0x1414ff2f0
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_setSize_hknpCompressedHeightFieldShape {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<uint16_t, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(uint16_t));
    }
    m_size = n;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_setSize_hknpCompressedHeightFieldShape
