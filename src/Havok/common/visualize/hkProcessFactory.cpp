// Functions of Havok/common/visualize/hkProcessFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1419d1020
namespace ns_hkProcessFactory_getProcessName {
struct Element
{
    uint64_t value;
    uint64_t unk08;
    uint64_t unk10;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Element* elements;
    uint64_t unk20;
    CRITICAL_SECTION* criticalSection;
};

uint64_t hkProcessFactory_getProcessName(Container* container, int index)
{
    EnterCriticalSection(container->criticalSection);
    uint64_t result = container->elements[index].value & ~1ULL;
    LeaveCriticalSection(container->criticalSection);
    return result;
}
}   // namespace ns_hkProcessFactory_getProcessName

// @f4 0x1419d1070
namespace ns_hkProcessFactory_getProcessId {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

int hkString_strCmp(const char* a, const char* b);

struct ProcessIdPair
{
    uint64_t name;
    uint64_t field08;
    uint64_t field10;
};

class hkReferencedObject
{
public:
    uint64_t field00;
    uint64_t field08;
};

class hkProcessFactory
{
public:
    int getProcessId(char const* name);

    hkReferencedObject base;
    int m_freeTag;
    int pad14;
    ProcessIdPair* m_name2creationFunctionData;
    int m_name2creationFunctionCount;
    int pad24;
    void* m_criticalSection;
};

// src: PC_PDB_2019 0x1419d1070
int hkProcessFactory::getProcessId(char const* name)
{
    EnterCriticalSection(m_criticalSection);
    int index = 0;
    if (m_name2creationFunctionCount > 0)
    {
        uint64_t offset = 0;
        do
        {
            uint64_t storedName = *(uint64_t*)((uint8_t*)m_name2creationFunctionData + offset) & 0xfffffffffffffffeULL;
            int result;
            if (storedName != 0)
            {
                if (name == 0)
                {
                    result = -1;
                }
                else
                {
                    result = hkString_strCmp((const char*)storedName, name);
                }
            }
            else
            {
                result = name == 0 ? 0 : -1;
            }
            if (result == 0)
            {
                LeaveCriticalSection(m_criticalSection);
                return index;
            }
            ++index;
            offset += 0x18;
        } while (index < m_name2creationFunctionCount);
    }
    LeaveCriticalSection(m_criticalSection);
    return -1;
}
}   // namespace ns_hkProcessFactory_getProcessId

// @f4 0x1419d1110
namespace ns_hkProcessFactory_createProcess_char {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t hkProcessFactory_getProcessId(uint64_t, uint64_t);
extern uint64_t hkProcessFactory_createProcess_int(uint64_t, uint32_t, uint64_t);

uint64_t hkProcessFactory_createProcess_char(int64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;
  int value2;
  uint64_t value3;

  value1 = *(uint64_t *)(argument1 + 0x28);
  EnterCriticalSection((void *)(value1));
  value2 = (int)hkProcessFactory_getProcessId((uint64_t)(argument1), (uint64_t)(argument2));
  if (value2 < 0) {
    value3 = 0;
  }
  else {
    value3 = hkProcessFactory_createProcess_int((uint64_t)(argument1), (uint32_t)(value2), (uint64_t)(argument3));
  }
  LeaveCriticalSection((void *)(value1));
  return value3;
}
}   // namespace ns_hkProcessFactory_createProcess_char

// @f4 0x1419d1190
namespace ns_hkProcessFactory_createProcess_int {
typedef uint64_t (*Callback1R)(uint64_t);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

uint64_t hkProcessFactory_createProcess_int(int64_t argument1,int argument2,uint64_t argument3)
{
  uint64_t value1;
  uint64_t value2;

  value1 = *(uint64_t *)(argument1 + 0x28);
  EnterCriticalSection((void *)(value1));
  value2 = ((Callback1R)(*(uint64_t *)(*(int64_t *)(argument1 + 0x18) + 8 + (int64_t)argument2 * 0x18)))((uint64_t)(argument3));
  LeaveCriticalSection((void *)(value1));
  return value2;
}
}   // namespace ns_hkProcessFactory_createProcess_int

// @f4 0x1419d1200
namespace ns_hkProcessFactorycreate {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkProcessFactory_ctor(uint64_t);

void hkProcessFactorycreate(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x30));
  if (value1 == 0) {
    return;
  }
  hkProcessFactory_ctor((uint64_t)(value1));
  return;
}
}   // namespace ns_hkProcessFactorycreate

// @f4 0x1419d1240
namespace ns_hkArrayUtil_construct_hkProcessFactory_ProcessIdPair {
struct Item24
{
    uint8_t unk00[0x18];
};

void hkStringPtr_ctor(Item24* item);

void hkArrayUtil_construct_hkProcessFactory_ProcessIdPair(Item24* items, int count)
{
    if (count <= 0)
        return;

    uint64_t remaining = (uint32_t)count;
    Item24* current = items;
    do
    {
        if (current != 0)
            hkStringPtr_ctor(current);
        current = (Item24*)((uint8_t*)current + 0x18);
        --remaining;
    } while (remaining != 0);
}
}   // namespace ns_hkArrayUtil_construct_hkProcessFactory_ProcessIdPair

// @f4 0x1419d1280
namespace ns_hkArrayUtil_destruct_hkProcessFactory_ProcessIdPair {
void hkStringPtr_dtor(void* entry);

struct Entry {
    char unk00[0x18];
};

struct Table {
    Entry entries[1];
};

void hkArrayUtil_destruct_hkProcessFactory_ProcessIdPair(Table* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&table->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkProcessFactory_ProcessIdPair

// @f4 0x1419d1310
namespace ns_hkProcessFactory_ProcessIdPair_ctor {
void hkStringPtr_ctor(void*);

void* hkProcessFactory_ProcessIdPair_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace ns_hkProcessFactory_ProcessIdPair_ctor

// @f4 0x1419d1330
namespace ns_hkArray_hkProcessFactory_ProcessIdPair_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1419d1330
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

namespace hkProcessFactory
{
	struct ProcessIdPair
	{
	public:
		hkStringPtr m_member;
		char m_tail[16];

		~ProcessIdPair() {}
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1419d1330
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<hkProcessFactory::ProcessIdPair, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkProcessFactory_ProcessIdPair_hkContainerHeapAllocator_dtor

// @f4 0x1419d13d0
namespace ns_hkProcessFactory_operator_new {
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

void hkProcessFactory_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkProcessFactory_operator_new

// @f4 0x1419d1400
namespace ns_hkProcessFactory_ProcessIdPair_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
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
    uint32_t m_refObjLocalStore;
};

void hkProcessFactory_ProcessIdPair_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkProcessFactory_ProcessIdPair_operator_delete

// @f4 0x1419d1440
namespace ns_hkProcessFactory_operator_delete {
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

void hkProcessFactory_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkProcessFactory_operator_delete

// @f4 0x1419d14a0
namespace ns_hkProcessFactory_ProcessIdPair_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkStringPtr_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkStringPtr_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkProcessFactory_ProcessIdPair_scalar_deleting_dtor

// @f4 0x1419d14f0
namespace ns_hkProcessFactory_scalar_deleting_dtor {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // __imp_TlsGetValue
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
template <class T> class hkSingleton { public: virtual ~hkSingleton(); };
class hkProcessFactory : public hkReferencedObject, public hkSingleton<hkProcessFactory> {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    virtual ~hkProcessFactory();
    void* hkProcessFactory_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
    uint64_t m_name2creationFunction[2];
    uint64_t m_unk28;
};

// src: PC_PDB_2019 0x1419d14f0
void* hkProcessFactory::hkProcessFactory_scalar_deleting_dtor(unsigned flags) {
    this->hkProcessFactory::~hkProcessFactory();
    if (flags & 1)
        hkProcessFactory::operator delete(this, sizeof(hkProcessFactory));
    return this;
}
}   // namespace ns_hkProcessFactory_scalar_deleting_dtor

// @f4 0x1419d1550
namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_clearAndDeallocate {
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
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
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
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
class hkProcessFactory { public: struct ProcessIdPair { hkStringPtr m_name; int m_id; void* m_func; }; };
typedef hkProcessFactory::ProcessIdPair DynNodeCtx;
template <class T> __forceinline void hkArrayDestruct(T* p, int n) {
    for (int i = n - 1; i >= 0; --i)
        p[i].~T();
}

// src: PC_PDB_2019 0x1419d1550
template <>
void hkArrayBase<DynNodeCtx>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkArrayDestruct(m_data, m_size);
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(DynNodeCtx));
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    m_data = 0;
}
}   // namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_clearAndDeallocate

// @f4 0x1419d1680
namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkProcessFactory_ProcessIdPair_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_reserve

// @f4 0x1419d16d0
namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlags;
};

class hkProcessFactory
{
public:
    struct ProcessIdPair
    {
        hkStringPtr m_processName;
        unsigned __int64 m_processId;
        unsigned __int64 m_flags;
    };
};

template<typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x1419d16d0
template<>
void hkArrayBase<hkProcessFactory::ProcessIdPair>::clear()
{
    hkProcessFactory::ProcessIdPair* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
    {
        data[i].m_processName.~hkStringPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkProcessFactory_ProcessIdPair_clear

// @f4 0x1419d1720
namespace ns_hkArray_clearAndDeallocate_hkProcessFactory {
extern "C" void hkStringPtr_dtor(void* a) throw();

struct Node {
    uint8_t data[0x18];
};

struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Array {
    Node* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_clearAndDeallocate_hkProcessFactory();
};

void Array::hkArray_clearAndDeallocate_hkProcessFactory()
{
    Node* arr = data;
    for (int i = size - 1; i >= 0; --i) {
        hkStringPtr_dtor(&arr[i]);
    }
    size = 0;
    if (capacityAndFlags >= 0) {
        ((Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Node));
    }
    data = 0;
    capacityAndFlags = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkProcessFactory

// @f4 0x142ae68b0
namespace ns_init_hkSingletonRegisterhkProcessFactory {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkProcessFactory_m_next;
    extern float hkSingletonRegisterhkProcessFactory;
}

void init_hkSingletonRegisterhkProcessFactory() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkProcessFactory_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkProcessFactory;
}
}   // namespace ns_init_hkSingletonRegisterhkProcessFactory
