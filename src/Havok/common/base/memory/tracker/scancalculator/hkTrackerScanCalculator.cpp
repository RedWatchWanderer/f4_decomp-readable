// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerScanCalculator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <windows.h>

// @f4 0x141ac0e80
namespace ns_hkTrackerScanCalculator_createSnapshot {
struct Manager
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
};

extern void* hkMemoryTracker_s_singleton;

void hkTrackerTypeInit_registerTypes(Manager* manager);
uint64_t hkTrackerScanCalculator_createSnapshot_2(uint64_t arg1, uint64_t arg2, uint64_t arg3);

uint64_t hkTrackerScanCalculator_createSnapshot(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    hkTrackerTypeInit_registerTypes((*reinterpret_cast<Manager**>(&hkMemoryTracker_s_singleton)));
    uint64_t result = hkTrackerScanCalculator_createSnapshot_2(arg1, arg2, arg3);
    if ((*reinterpret_cast<Manager**>(&hkMemoryTracker_s_singleton)) != 0)
        (*reinterpret_cast<Manager**>(&hkMemoryTracker_s_singleton))->unk38();
    return result;
}
}   // namespace ns_hkTrackerScanCalculator_createSnapshot

// @f4 0x141ac1490
namespace ns_hkArray_void_hkContainerHeapAllocator_dtor_hkTrackerScanCalculator {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac1490)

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
}   // namespace ns_hkArray_void_hkContainerHeapAllocator_dtor_hkTrackerScanCalculator

// @f4 0x141ac1500
namespace ns_hkTrackerLayoutBlock_dtor {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator = hkContainerHeapAllocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkTrackerLayoutBlock
{
public:
	~hkTrackerLayoutBlock();

	uint8_t unk00[0x20];
	hkArray<const void*> m_children;  // 20
};

// src: PC_PDB_2019 0x141ac1500
hkTrackerLayoutBlock::~hkTrackerLayoutBlock()
{
}
}   // namespace ns_hkTrackerLayoutBlock_dtor

// @f4 0x141ac1570
namespace ns_hkTrackerLayoutBlock_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkTrackerLayoutBlock_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  return;
}
}   // namespace ns_hkTrackerLayoutBlock_operator_new

// @f4 0x141ac15a0
namespace ns_hkTrackerScanSnapshot_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkTrackerScanSnapshot_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkTrackerScanSnapshot_operator_new

// @f4 0x141ac15d0
namespace ns_hkTrackerLayoutBlock_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hkTrackerLayoutBlock_operator_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        Allocator* allocator = (Allocator*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace ns_hkTrackerLayoutBlock_operator_delete

// @f4 0x141ac1630
namespace ns_hkTrackerLayoutBlock_scalar_deleting_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

class Destructor {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t flags);
};

struct ThreadState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Destructor* destructor;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ValueBuffer {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* data;
    uint32_t unk28;
    int32_t count;
};

ValueBuffer* hkTrackerLayoutBlock_scalar_deleting_dtor(ValueBuffer* buffer, uint32_t flags)
{
    int32_t count = buffer->count;
    buffer->unk28 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadState* state = static_cast<ThreadState*>(tls);
        Destructor* destructor = state->destructor;
        destructor->unk10(buffer, 0x30);
    }
    return buffer;
}
}   // namespace ns_hkTrackerLayoutBlock_scalar_deleting_dtor

// @f4 0x141ac16c0
namespace ns_hkArrayBase_void_clearAndDeallocate_hkTrackerScanCalculator {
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

void hkArrayBase_void_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_void_clearAndDeallocate_hkTrackerScanCalculator

// @f4 0x141ac1720
namespace ns_hkArrayBase_hkTrackerLayoutBlock_pushBack {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
namespace hkArrayUtilC {
template <class T> inline void construct(T* t, int n, const T& tcopy) {
    for (int i = 0; i < n; ++i)
        t[i] = tcopy;
}
}
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    void clear() { m_size = 0; }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void pushBack(const T& t) {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(T));
        m_data[m_size++] = t;
    }
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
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
struct hkTrackerLayoutBlock;

// src: PC_PDB_2019 0x141ac1720
template <>
void hkArrayBase<const hkTrackerLayoutBlock*>::_pushBack(hkMemoryAllocator& alloc, const hkTrackerLayoutBlock* const& t) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, sizeof(const hkTrackerLayoutBlock*));
    hkArrayUtilC::construct(m_data + m_size, 1, t);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkTrackerLayoutBlock_pushBack

// @f4 0x141ac1780
namespace ns_hkArray_void_hkContainerHeapAllocator_clearAndDeallocate_hkTrackerScanCalculator {
// src: PC_PDB_2019 0x140060630 (twin 0x141ac1780)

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
}   // namespace ns_hkArray_void_hkContainerHeapAllocator_clearAndDeallocate_hkTrackerScanCalculator

// @f4 0x141ac1830
namespace ns_hkArray_hkTrackerLayoutBlock_hkContainerTempAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerTempAllocator_s_alloc;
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
}   // namespace ns_hkArray_hkTrackerLayoutBlock_hkContainerTempAllocator_pushBack
