// Functions of Havok/common/serialize/copier/hkObjectCopier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>

// @f4 0x1419c8da0
namespace ns_hkObjectCopier_ctor {
extern uint8_t hkObjectCopier_vftable[];

uint64_t * hkObjectCopier_ctor(uint64_t *argument1,uint32_t *argument2,uint32_t *argument3,uint32_t argument4)
{
  uint32_t value1;

  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(hkObjectCopier_vftable);
  *(uint32_t *)(argument1 + 2) = *argument2;
  value1 = *argument3;
  *(uint32_t *)(argument1 + 3) = argument4;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value1;
  *(bool *)((int64_t)argument1 + 0x1c) =
       *(char *)((int64_t)argument1 + 0x11) != *(char *)((int64_t)argument1 + 0x15);
  return argument1;
}
}   // namespace ns_hkObjectCopier_ctor

// @f4 0x1419c8de0
namespace ns_hkObjectCopier_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkObjectCopier_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkObjectCopier_dtor

// @f4 0x1419c91d0
namespace ns_hkObjectCopier_areMembersCompatible {
uint64_t hkObjectCopier_areMembersCompatible(uint64_t argument1,int64_t argument2,int64_t argument3)
{
  if ((*(char *)(argument2 + 0x18) == *(char *)(argument3 + 0x18)) &&
     ((*(char *)(argument2 + 0x19) == *(char *)(argument3 + 0x19) ||
      (*(char *)(argument2 + 0x18) == '\x18')))) {
    return 1;
  }
  return 0;
}
}   // namespace ns_hkObjectCopier_areMembersCompatible

// @f4 0x1419cb090
namespace ns_objectCopier_calcCArraySize {
class hkClassMember
{
public:
    int getCstyleArraySize() const;
};

// src: PC_PDB_2019 0x1419cb090
int objectCopier_calcCArraySize(const hkClassMember* member)
{
    if (member->getCstyleArraySize())
        return member->getCstyleArraySize();
    return 1;
}
}   // namespace ns_objectCopier_calcCArraySize

// @f4 0x1419cb0c0
namespace ns_writeZeros {
class hkOArchive {
public:
    int writeRaw(const void* buf, int nbytes);
};

int writeZeros(hkOArchive& ar, int size, hkArray<hkUint8>& buf) {
    buf.setSize(size, 0);
    return ar.writeRaw(buf.begin(), size);
}
}   // namespace ns_writeZeros

// @f4 0x1419cb160
namespace ns_writeUlongArray {
class hkOArchive {
public:
    void writeArrayGeneric(const void* data, int elemSize, int count);
};

void writeUlongArray(hkOArchive& oa, int elemSize, int count, const hkUint64* ptrs) {
    if (elemSize == 8) {
        oa.writeArrayGeneric(ptrs, elemSize, count);
        return;
    }
    hkUint32* buf = hkAllocateStack<hkUint32>(count);
    for (int i = 0; i < count; ++i) {
        buf[i] = (hkUint32)ptrs[i];
    }
    oa.writeArrayGeneric(buf, elemSize, count);
    hkDeallocateStack<hkUint32>(buf, count);
}
}   // namespace ns_writeUlongArray

// @f4 0x1419cb460
namespace ns_saveCstring {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton

struct hkResult
{
    hkResult() {}
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    int m_enum;
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

namespace hkString
{
    int strLen(const char* s);
}

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    static void copy(T* dest, const T* src, int count) { while (count--) *dest++ = *src++; }
    void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        copy(m_data + m_size, &t, 1);
        ++m_size;
    }
};

class hkStreamWriter
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual int tell() const;       // 0x48
};

class hkOArchive
{
public:
    hkStreamWriter* getStreamWriter();
    int writeRaw(const void* buf, int nbytes);
};

struct hkObjectCopierFixup
{
    int m_fromOffset;
    int m_toOffset;
};

void objectCopierPadUp(hkStreamWriter* writer, int alignment);   // objectCopierPadUp

// src: PC_PDB_2019 0x1419cb460
hkResult saveCstring(const char* dataIn, int klassMemOffset, int extrasStart, hkOArchive& dataOut, hkArray<hkObjectCopierFixup>& fixups)
{
    objectCopierPadUp(dataOut.getStreamWriter(), 2);
    hkStreamWriter* writer = dataOut.getStreamWriter();
    hkObjectCopierFixup fixup;
    fixup.m_fromOffset = klassMemOffset;
    fixup.m_toOffset = extrasStart + writer->tell();
    fixups.pushBack(fixup);
    dataOut.writeRaw(dataIn, hkString::strLen(dataIn) + 1);
    hkResult result;
    result.m_enum = hkResult::HK_SUCCESS;
    return result;
}
}   // namespace ns_saveCstring

// @f4 0x1419cb600
namespace ns_min2_int {
int min2_int(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_min2_int

// @f4 0x1419cb610
namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_RelArrayFixup_hkContainerTempAllocator_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_ctor

// @f4 0x1419cb630
namespace ns_hkArrayBase_RelArrayFixup_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_RelArrayFixup_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_RelArrayFixup_ctor

// @f4 0x1419cb650
namespace ns_hkLocalArray_char_ctor_hkObjectCopier {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    void* allocateFromNewSlab(int nbytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <typename T>
T* hkAllocateStack(int n, const char* what = 0) {
    (void)what;
    hkLifoAllocator& a = hkMemoryRouter::getInstance().stack();
    return static_cast<T*>(a.fastBlockAlloc((n * static_cast<int>(sizeof(T)) + 127) & ~127));
}
template <class T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T>
class hkLocalArray : public hkArrayBase<T> {
public:
    hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};

// src: PC_PDB_2019 0x1419cb650
template hkLocalArray<char>::hkLocalArray(int capacity);
}   // namespace ns_hkLocalArray_char_ctor_hkObjectCopier

// @f4 0x1419cb700
namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
namespace {
struct RelArrayFixup { uint64_t a, b, c, d, e; };
}

// hkArray<(anonymous namespace)::RelArrayFixup, hkContainerTempAllocator>::~hkArray
void hkArray_RelArrayFixup_hkContainerTempAllocator_dtor(hkArray<RelArrayFixup, hkContainerTempAllocator>* apArray) {
    apArray->~hkArray();
}
}   // namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_dtor

// @f4 0x1419cb820
namespace ns_hkObjectCopier_operator_delete {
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

void hkObjectCopier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkObjectCopier_operator_delete

// @f4 0x1419cb880
namespace ns_hkObjectCopier_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkObjectCopier_dtor(hkReferencedObject* self);

void* hkObjectCopier_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkObjectCopier_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkObjectCopier_scalar_deleting_dtor

// @f4 0x1419cb8e0
namespace ns_hkArrayBase_RelArrayFixup_clearAndDeallocate {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_RelArrayFixup_clearAndDeallocate(Buffer* buffer, Allocator* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace ns_hkArrayBase_RelArrayFixup_clearAndDeallocate

// @f4 0x1419cb930
namespace ns_hkArrayBase_hkRelocationInfo_Finish_pushBack {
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

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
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

class hkRelocationInfo
{
public:
    struct Finish
    {
    public:
        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x1419cb930
template <>
void hkArrayBase<hkRelocationInfo::Finish>::_pushBack(hkMemoryAllocator& alloc, hkRelocationInfo::Finish const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkRelocationInfo::Finish)));
    hkArrayUtil::constructWithCopy<hkRelocationInfo::Finish>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Finish_pushBack

// @f4 0x1419cb990
namespace ns_hkArrayBase_hkRelocationInfo_Global_pushBack {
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

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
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

class hkRelocationInfo
{
public:
    struct Global
    {
    public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
    };
};

// src: PC_PDB_2019 0x1419cb990
template <>
void hkArrayBase<hkRelocationInfo::Global>::_pushBack(hkMemoryAllocator& alloc, hkRelocationInfo::Global const& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(hkRelocationInfo::Global)));
    hkArrayUtil::constructWithCopy<hkRelocationInfo::Global>(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkRelocationInfo_Global_pushBack

// @f4 0x1419cba00
namespace ns_hkArrayBase_RelArrayFixup_pushBack {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_RelArrayFixup_pushBack(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
        sub->m18 = apArg3->m18;
        sub->m20 = apArg3->m20;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_RelArrayFixup_pushBack

// @f4 0x1419cba80
namespace ns_hkRelocationInfo_addFinish {
class Allocator;
struct ElementArray;

union FirstValue
{
    uint32_t low;
    uint64_t full;
    uint8_t pad[16];
};

struct PairEntry
{
    uint64_t first;
    uint64_t second;
};

struct PairArray
{
    PairEntry* data;
    int32_t size;
    uint32_t capacity;
};

struct PairOwner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
};

extern Allocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,ElementArray*,uint32_t);

void hkRelocationInfo_addFinish(PairOwner* owner, uint32_t first, uint64_t second)
{
    uint32_t capacity = owner->unk2c;
    PairArray* array = (PairArray*)&owner->unk20;

    FirstValue key;
    key.low = first;

    if (array->size == (int32_t)(capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (ElementArray*)array, 0x10);

    PairEntry* entry = array->data + array->size;
    entry->first = key.full;
    entry->second = second;
    ++array->size;
}
}   // namespace ns_hkRelocationInfo_addFinish

// @f4 0x1419cbae0
namespace ns_hkRelocationInfo_addGlobal {
// Havok 2014.1 hkRelocationInfo.h
template<typename T, typename A> class hkStorageStringMap;

class hkRelocationInfo
{
public:
	struct Local
	{
		int m_fromOffset;
		int m_toOffset;
	};

	struct Global
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		Global(int f, void* ta, const hkClass* k, hkBool32 related)
			: m_fromOffset(f),
			  m_toAddress(ta),
			  m_toClass(k),
			  m_related(related)
		{
		}
		int m_fromOffset;
		void* m_toAddress;
		const hkClass* m_toClass;
		hkBool32 m_related;
	};

	struct Finish
	{
		int m_fromOffset;
		const char* m_className;
	};

	struct Import
	{
		int m_fromOffset;
		const char* m_identifier;
	};

	void addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related);

	hkArray<Local> m_local;
	hkArray<Global> m_global;
	hkArray<Finish> m_finish;
	hkArray<Import> m_imports;
	hkStorageStringMap<int, hkContainerHeapAllocator>* m_pool;
};

// src: PC_PDB_2019 0x1419cbae0
void hkRelocationInfo::addGlobal(int fromOffset, void* toAddr, const hkClass* klass, hkBool32 related)
{
	m_global.pushBack(Global(fromOffset, toAddr, klass, related));
}
}   // namespace ns_hkRelocationInfo_addGlobal

// @f4 0x1419cbb90
namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1419cbb90
// Real name: hkArray<`anonymous namespace'::RelArrayFixup,hkContainerTempAllocator>::clearAndDeallocate
// Original source file: Havok/Common/Serialize/Copier/hkObjectCopier.cpp
//
// Empties the fixup array: the used count goes to zero, the block goes back to the
// container temp allocator, and the array is left pointing at nothing with the
// "do not deallocate" flag set.

// The element the copier's fixup array holds (40 bytes).
namespace
{
	struct RelArrayFixup
	{
		int m_fromPointer;
		int m_toPointer;
		int m_objectIndex;
		int m_typeIndex;
		int m_count;
		int m_flags;
		int m_objectSize;
		int m_elementSize;
		int m_alignment;
		int m_padding;
	};
}

// The allocator interface the array hands its block back to.
class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p);
	virtual void* bufAlloc(int& reqSizeInBytes, int alignment);
	virtual void* bufRealloc(void* p, int& reqSizeInBytes, int alignment);
	virtual void free(void* p, int numBytes);
};

// The container temp allocator singleton; its vtable is the first word.
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

// hkArrayBase: the block, the used count, and the capacity together with its flags.
struct hkArrayBase
{
	RelArrayFixup* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// Gives a block back, in bytes, to the allocator that supplied it.
static void deallocateArrayBlock(void* p, int numBytes, hkMemoryAllocator& alloc)
{
	alloc.free(p, numBytes);
}

void hkArray_RelArrayFixup_hkContainerTempAllocator_clearAndDeallocate(hkArrayBase* self)
{
	int capacityAndFlags = self->m_capacityAndFlags;
	self->m_size = 0;
	if (capacityAndFlags >= 0)
	{
		deallocateArrayBlock(self->m_data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(RelArrayFixup),
			hkContainerTempAllocator_s_alloc);
	}
	self->m_data = 0;
	self->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1419cbc20
namespace ns_hkObjectCopier_lookupClass {
// src: PC_PDB_2019 0x1419cbc20  virtual hkClass const* hkObjectCopier::lookupClass(hkClass const& klass)
void* hkObjectCopier_lookupClass(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkObjectCopier_lookupClass

// @f4 0x1419cbc30
namespace ns_hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_pushBack {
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

class hkRelocationInfo
{
public:
    struct Finish
    {
    public:
        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x1419cbc30
template <>
void hkArray<hkRelocationInfo::Finish, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Finish const& t)
{
    this->_pushBack(hkContainerHeapAllocator::get(), t);
}
}   // namespace ns_hkArray_hkRelocationInfo_Finish_hkContainerHeapAllocator_pushBack

// @f4 0x1419cbc90
namespace ns_hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_pushBack {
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

class hkRelocationInfo
{
public:
    struct Global
    {
    public:
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
    };
};

// src: PC_PDB_2019 0x1419cbc90
template <>
void hkArray<hkRelocationInfo::Global, hkContainerHeapAllocator>::pushBack(hkRelocationInfo::Global const& t)
{
    this->_pushBack(hkContainerHeapAllocator::get(), t);
}
}   // namespace ns_hkArray_hkRelocationInfo_Global_hkContainerHeapAllocator_pushBack

// @f4 0x1419cbd00
namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_pushBack {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char hkContainerTempAllocator_s_alloc[];
void* hkArrayUtil_reserveMore(void*, Object*, int);

// src: PC_PDB_2019 names this hkArray<RelArrayFixup, hkContainerTempAllocator>::pushBack with RelArrayFixup in an
// anonymous namespace, which does not bind, so the placeholder stays
void hkArray_RelArrayFixup_hkContainerTempAllocator_pushBack(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(hkContainerTempAllocator_s_alloc, apArg1, 0x28);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 40);
        sub->m0 = apArg2->m0;
        sub->m8 = apArg2->m8;
        sub->m10 = apArg2->m10;
        sub->m18 = apArg2->m18;
        sub->m20 = apArg2->m20;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArray_RelArrayFixup_hkContainerTempAllocator_pushBack
