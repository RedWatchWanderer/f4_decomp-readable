// Functions of Havok/common/base/system/io/writer/array/hkArrayStreamWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>
#include "havok_base.h"

// @f4 0x1418e3010
namespace ns_hkMemoryTrackStreamReader_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x4];
    int m1c; // +0x1c
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkMemoryTrackStreamReader_vftable[];
void hkMemoryTrack_dtor(void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkMemoryTrackStreamReader_dtor(Object* apArg1)
{
    apArg1->m0 = hkMemoryTrackStreamReader_vftable;
    if (apArg1->m1c == 1)
    {
        if (apArg1->m10 != 0)
        {
            void* value = apArg1->m10;
            hkMemoryTrack_dtor(apArg1->m10);
            TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(value, 0x20);
            apArg1->m0 = hkBaseObject_vftable;
            return hkBaseObject_vftable;
        }
        apArg1->m0 = hkBaseObject_vftable;
        return hkBaseObject_vftable;
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkMemoryTrackStreamReader_dtor

// @f4 0x1418e30a0
namespace ns_hkMemoryTrackStreamReader_read {
// src: PC_PDB_2019 0x1418e2ef0
class hkMemoryTrack
{
public:
    void read(void* buf, int nbytes);
    void unloadReadSectors();
    void clear();

    int getSize() const
    {
        return (m_numUnloadedSectors - 1 + m_sectors.getSize()) * m_sectorSize + m_lastSectorSize;
    }

    int getAvailable() const
    {
        return getSize() - m_readOffset;
    }

    int getReadOffset() const
    {
        return m_readOffset;
    }

private:
    // src: reasoned from the track size and read position
    int m_sectorSize;
    int m_lastSectorSize;
    int m_readOffset;
    int m_numUnloadedSectors;
    hkArray<unsigned char*> m_sectors;
};

// src: RTTI and stream reader virtual methods
class hkStreamReader : public hkReferencedObject
{
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void* buf, int nbytes) = 0;
};

// src: PC_PDB_2019 0x1418e30a0
class hkMemoryTrackStreamReader : public hkStreamReader
{
public:
    virtual hkBool isOk() const;
    virtual int read(void* buf, int nbytes);

private:
    enum MemoryType : int;
    const hkMemoryTrack* m_track;
    int m_overflowOffset;
    MemoryType m_memType;
    bool m_unloadSectorsAfterRead;
};

// src: PC_PDB_2019 0x1418e30a0
int hkMemoryTrackStreamReader::read(void* buf, int nbytes)
{
    if (isOk()) {
        const int bytesRead = hkMath::min2(nbytes, m_track->getAvailable());
        if (nbytes > m_track->getAvailable()) {
            m_overflowOffset = m_track->getReadOffset() + nbytes;
            return 0;
        }

        const_cast<hkMemoryTrack*>(m_track)->read(buf, bytesRead);
        if (m_unloadSectorsAfterRead) {
            const_cast<hkMemoryTrack*>(m_track)->unloadReadSectors();
            if (m_track->getReadOffset() == m_track->getSize()) {
                const_cast<hkMemoryTrack*>(m_track)->clear();
                m_overflowOffset = -1;
            }
        }

        return bytesRead;
    }

    return 0;
}
}   // namespace ns_hkMemoryTrackStreamReader_read

// @f4 0x1418e3190
namespace ns_hkMemoryTrackStreamReader_skip {
struct Obj
{
    int hkMemoryTrackStreamReader_skip();
};

int Obj::hkMemoryTrackStreamReader_skip()
{
    return 0;
}
}   // namespace ns_hkMemoryTrackStreamReader_skip

// @f4 0x1418e31a0
namespace ns_hkArrayStreamWriter_clear {
struct HashSlot;
struct HashTable;

struct ByteBuffer
{
    uint8_t* data;
    uint32_t length;
    uint32_t capacity;
};

struct Slot
{
    uint32_t value;
};

struct Owner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    ByteBuffer* buffer;
    void* key;
    uint32_t unk20;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

void hkArrayStreamWriter_clear(Owner* owner)
{
    owner->buffer->length = 0;
    owner->unk20 = 0;

    int wanted = owner->buffer->length + 1;
    int count = owner->buffer->capacity & 0x3fffffff;
    if (count < wanted)
    {
        int doubled = count * 2;
        if (wanted < doubled)
            wanted = doubled;
        Slot slot;
        hkArrayUtil_reserve((HashSlot*)&slot, owner->key, (HashTable*)owner->buffer, wanted, 1);
    }

    owner->buffer->data[(int64_t)(int32_t)owner->buffer->length] = 0;
}
}   // namespace ns_hkArrayStreamWriter_clear

// @f4 0x1418e3210
namespace ns_hkArrayStreamWriter_write {
struct hkMemoryAllocator;

struct hkArrayBaseChar
{
    char* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkResult_8e3210
{
    int m_value;
};

extern "C" hkResult_8e3210 hkArrayUtil_reserve(hkResult_8e3210* result, hkMemoryAllocator* allocator, void** data, int capacity,
                                  int elementSize);
extern "C" void hkString_memCpy(void* dst, const void* src, int size);

class hkArrayStreamWriter
{
public:
    virtual int write(void const* mem, int size);

    uint8_t pad8[0x8];
    hkArrayBaseChar* m_arr;
    hkMemoryAllocator* m_allocator;
    int m_offset;
    int m_ownerShip;
};

// src: PC_PDB_2019 0x1418e3210
int hkArrayStreamWriter::write(void const* mem, int size)
{
    hkArrayBaseChar* arr = m_arr;
    int oldSize = arr->m_size;
    int available = oldSize - m_offset;
    int newSize;

    if (size > available)
    {
        newSize = oldSize - available + size;
        int capacity = arr->m_capacityAndFlags & 0x3fffffff;
        int required = newSize + 1;
        if (capacity < required)
        {
            int doubled = capacity + capacity;
            if (required < doubled)
                required = doubled;
            hkResult_8e3210 result;
            hkArrayUtil_reserve(&result, m_allocator, (void**)&arr->m_data, required, 1);
        }
        m_arr->m_size = newSize;
        m_arr->m_data[newSize] = 0;
    }
    else
    {
        newSize = oldSize;
        if ((arr->m_capacityAndFlags & 0x3fffffff) > newSize)
            arr->m_data[newSize] = 0;
    }

    hkString_memCpy(&m_arr->m_data[m_offset], mem, size);
    m_offset += size;
    return size;
}
}   // namespace ns_hkArrayStreamWriter_write

// @f4 0x1418e32e0
namespace ns_hkArrayStreamWriter_seek {
class hkMemoryAllocator;

// src: Havok (hkResultEnum)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
inline void constructWithCopy(T* p, int n, const T& fill)
{
    for (int i = 0; i < n; ++i)
        p[i] = fill;
}

// src: Havok (hkArrayBase<T>, reduced to what seek uses)
template <class T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void reserve(hkMemoryAllocator& alloc, int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        reserve(alloc, n);
        constructWithCopy(m_data + m_size, n - m_size, fill);
        m_size = n;
    }

    void setSizeUnchecked(int n) { m_size = n; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: Havok (hkStreamWriter)
class hkStreamWriter
{
public:
    enum SeekWhence
    {
        STREAM_SET = 0,
        STREAM_CUR = 1,
        STREAM_END = 2
    };

    virtual ~hkStreamWriter();

    int m_memSizeAndFlags;      // 08
};

// src: PC_PDB_2019 0x1418e32e0
class hkArrayStreamWriter : public hkStreamWriter
{
public:
    virtual hkResult seek(int offset, SeekWhence whence);

    hkArrayBase<char>* m_arr;           // 10
    hkMemoryAllocator* m_allocator;     // 18
    int m_offset;                       // 20
    int m_ownerShip;                    // 24
};

// src: PC_PDB_2019 0x1418e32e0
hkResult hkArrayStreamWriter::seek(int offset, SeekWhence whence)
{
    int absOffset = m_offset;
    switch (whence)
    {
        case STREAM_SET:
            absOffset = offset;
            break;
        case STREAM_CUR:
            absOffset = m_offset + offset;
            break;
        case STREAM_END:
            absOffset = m_arr->getSize() - offset;
            break;
        default:
            break;
    }

    if (absOffset >= 0)
    {
        if (absOffset > m_arr->getSize())
        {
            m_arr->_setSize(*m_allocator, absOffset + 1, 0);
            m_arr->setSizeUnchecked(absOffset);
        }
        m_offset = absOffset;
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace ns_hkArrayStreamWriter_seek

// @f4 0x1418e3420
namespace ns_hkAllocateChunk_unsigned_char {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkAllocateChunk_unsigned_char(uint32_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkAllocateChunk_unsigned_char

// @f4 0x1418e3450
namespace ns_hkDeallocateChunk_unsigned_char {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkDeallocateChunk_unsigned_char(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace ns_hkDeallocateChunk_unsigned_char

// @f4 0x1418e34d0
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_dtor_hkArrayStreamWriter {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e34d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_dtor_hkArrayStreamWriter

// @f4 0x1418e3540
namespace ns_hkMemoryTrackStreamReader_operator_delete {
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

void hkMemoryTrackStreamReader_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMemoryTrackStreamReader_operator_delete

// @f4 0x1418e35a0
namespace ns_hkMemoryTrackStreamReader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryTrackStreamReader_dtor(void* self);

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
    hkMemoryTrackStreamReader_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryTrackStreamReader_scalar_deleting_dtor

// @f4 0x1418e3600
namespace ns_hkArrayBase_unsigned_char_clearAndDeallocate_hkArrayStreamWriter {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_unsigned_char_clearAndDeallocate_hkArrayStreamWriter(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_unsigned_char_clearAndDeallocate_hkArrayStreamWriter

// @f4 0x1418e3660
namespace ns_hkArrayBase_unsigned_char_pushBack_hkArrayStreamWriter {
class hkMemoryAllocator;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1418e3660
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, e);
	m_size++;
}

template void hkArrayBase<unsigned char*>::_pushBack(hkMemoryAllocator& alloc, unsigned char* const& e);
}   // namespace ns_hkArrayBase_unsigned_char_pushBack_hkArrayStreamWriter

// @f4 0x1418e36c0
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_clearAndDeallocate_hkArrayStreamWriter {
// src: PC_PDB_2019 0x140060630 (twin 0x1418e36c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_clearAndDeallocate_hkArrayStreamWriter

// @f4 0x1418e3780
namespace ns_hkMemoryTrackStreamReader_isOk {
// Private layouts, since the shared headers do not define these types yet.
struct hkBool {
    char m_bool;

    hkBool(bool value) : m_bool(value) {}
    hkBool(const hkBool& other) : m_bool(other.m_bool) {}
};

struct hkMemoryTrack {
    int m_scale;
    int m_bias;
    int m_reserved08;
    int m_count;
    int m_reserved10;
    int m_reserved14;
    int m_extent;
};

struct hkStreamReader {
    virtual ~hkStreamReader() {}
    void* m_reserved08;
};

class hkMemoryTrackStreamReader : public hkStreamReader {
public:
    enum MemoryType : int {
        MEMORY_TYPE_NONE = 0
    };

    virtual hkBool isOk() const;

    const hkMemoryTrack* m_track;
    int m_overflowOffset;
    MemoryType m_memType;
    bool m_unloadSectorsAfterRead;
};

// src: PC_PDB_2019 0x1418e3780
hkBool hkMemoryTrackStreamReader::isOk() const {
    const hkMemoryTrack* track = m_track;
    int end = (track->m_count - 1 + track->m_extent) * track->m_scale + track->m_bias;
    return hkBool(end > m_overflowOffset);
}
}   // namespace ns_hkMemoryTrackStreamReader_isOk

// @f4 0x1418e37b0
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_pushBack_hkArrayStreamWriter {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_pushBack_hkArrayStreamWriter
