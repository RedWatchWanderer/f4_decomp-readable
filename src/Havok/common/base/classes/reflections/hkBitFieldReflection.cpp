// Functions of Havok/common/base/classes/reflections/hkBitFieldReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de64f0
namespace ns_hkBitField_staticClass {
extern unsigned char hkBitFieldClass[];

void* hkBitField_staticClass()
{
    return hkBitFieldClass;
}
}   // namespace ns_hkBitField_staticClass

// @f4 0x141de6500
namespace ns_hkOffsetBitField_staticClass {
extern unsigned char hkOffsetBitFieldClass[];

void* hkOffsetBitField_staticClass()
{
    return hkOffsetBitFieldClass;
}
}   // namespace ns_hkOffsetBitField_staticClass

// @f4 0x141de6510
namespace ns_finishLoadedObjecthkBitField {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkBitField() {
}
}   // namespace ns_finishLoadedObjecthkBitField

// @f4 0x141de6520
namespace ns_cleanupLoadedObjecthkBitField {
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
void cleanupLoadedObjecthkBitField(ValueBuffer* buffer)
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
}   // namespace ns_cleanupLoadedObjecthkBitField

// @f4 0x141de6590
namespace ns_finishLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator() {
}
}   // namespace ns_finishLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator

// @f4 0x141de65a0
namespace ns_cleanupLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x141de65a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_cleanupLoadedObjecthkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator

// @f4 0x141de6610
namespace ns_finishLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator() {
}
}   // namespace ns_finishLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator

// @f4 0x141de6620
namespace ns_cleanupLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6620)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_cleanupLoadedObjecthkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator

// @f4 0x141de6690
namespace ns_finishLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator() {
}
}   // namespace ns_finishLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator

// @f4 0x141de66a0
namespace ns_cleanupLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x141de66a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_cleanupLoadedObjecthkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator

// @f4 0x141de6710
namespace ns_finishLoadedObjecthkOffsetBitField {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkOffsetBitField() {
}
}   // namespace ns_finishLoadedObjecthkOffsetBitField

// @f4 0x141de6720
namespace ns_cleanupLoadedObjecthkOffsetBitField {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6720)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_cleanupLoadedObjecthkOffsetBitField

// @f4 0x141de6790
namespace ns_finishLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator() {
}
}   // namespace ns_finishLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator

// @f4 0x141de67a0
namespace ns_cleanupLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator {
// src: PC_PDB_2019 0x140060630 (twin 0x141de67a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_cleanupLoadedObjecthkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator

// @f4 0x141de6860
namespace ns_hkBitFieldBase_dtor_hkOffsetBitFieldStorage {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6860)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkBitFieldBase_dtor_hkOffsetBitFieldStorage

// @f4 0x141de68c0
namespace ns_hkOffsetBitFieldStorage_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141de68c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkOffsetBitFieldStorage_dtor

// @f4 0x141de6920
namespace ns_hkOffsetBitField_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141de6920)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkOffsetBitField_dtor

// @f4 0x141de69d0
namespace ns_hkBitFieldBase_operator_delete_hkBitFieldStorage {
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

void hkBitFieldBase_operator_delete_hkBitFieldStorage(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkBitFieldBase_operator_delete_hkBitFieldStorage

// @f4 0x141de6a10
namespace ns_hkBitFieldBase_operator_delete_hkOffsetBitFieldStorage {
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

void hkBitFieldBase_operator_delete_hkOffsetBitFieldStorage(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkBitFieldBase_operator_delete_hkOffsetBitFieldStorage

// @f4 0x141de6a70
namespace ns_hkBitField_operator_delete {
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

void hkBitField_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkBitField_operator_delete

// @f4 0x141de6ab0
namespace ns_hkOffsetBitField_operator_delete {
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

void hkOffsetBitField_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkOffsetBitField_operator_delete

// @f4 0x141de6af0
namespace ns_hkBitFieldBase_scalar_deleting_dtor_hkBitFieldStorage {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkBitFieldBase_scalar_deleting_dtor_hkBitFieldStorage

// @f4 0x141de6b70
namespace ns_hkBitFieldBase_scalar_deleting_dtor_hkOffsetBitFieldStorage {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkBitFieldBase_scalar_deleting_dtor_hkOffsetBitFieldStorage

// @f4 0x141de6bf0
namespace ns_hkBitFieldStorage_scalar_deleting_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class Storage>
class hkBitFieldStorage {
public:
    static void operator delete(void*) {}
    void* hkBitFieldStorage_scalar_deleting_dtor(unsigned int flags);   // scalar deleting destructor
    Storage m_words;   // 00
    int m_numBits;     // 10
};
typedef hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > hkBitFieldStorageArr;

// src: PC_PDB_2019 0x141de6bf0 (scalar deleting destructor)
template <>
void* hkBitFieldStorageArr::hkBitFieldStorage_scalar_deleting_dtor(unsigned int flags) {
    this->~hkBitFieldStorage();
    if (flags & 1)
        hkBitFieldStorageArr::operator delete(this);
    return this;
}
}   // namespace ns_hkBitFieldStorage_scalar_deleting_dtor

// @f4 0x141de6c40
namespace ns_hkOffsetBitFieldStorage_scalar_deleting_dtor {
extern void* hkContainerHeapAllocator_s_alloc;

struct hkArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct BitFieldStorage {
    hkArray m_words;
};

// src: PC_PDB_2019 0x141de6c40
// Scalar deleting destructor: empties the array, frees its storage through the global allocator's virtual slot 4
// when the storage is owned, then resets it. The flags argument is unused. Returns the object.
void* hkOffsetBitFieldStorage_scalar_deleting_dtor(BitFieldStorage* self, unsigned int flags) {
    unsigned int n = self->m_words.m_capacityAndFlags;
    self->m_words.m_size = 0;
    if ((int)n >= 0) {
        void* data = self->m_words.m_data;
        void** vt = (void**)hkContainerHeapAllocator_s_alloc;
        int count = (n & 0x3fffffff) * 4;
        ((void (__fastcall*)(void*, void*, int))vt[4])(&hkContainerHeapAllocator_s_alloc, data, count);
    }
    self->m_words.m_data = 0;
    self->m_words.m_capacityAndFlags = 0x80000000;
    return self;
}
}   // namespace ns_hkOffsetBitFieldStorage_scalar_deleting_dtor

// @f4 0x141de6c90
namespace ns_hkBitField_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkBitField_scalar_deleting_dtor

// @f4 0x141de6d10
namespace ns_hkOffsetBitField_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkOffsetBitField_scalar_deleting_dtor

// @f4 0x142afed90
namespace ns_init_hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass;
extern const hkClassMember hkBitFieldBase_Members_hkBitFieldStorage[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
                      const hkClassInterface* interfaces, int32_t interfaceCount,
                      const hkClassEnum* enums, int32_t enumCount,
                      const hkClassMember* members, int32_t memberCount,
                      const void* defaults, const hkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass()
{
    hkClass_ctor(&hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass,
                  "hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator",
                  nullptr, 0x18, nullptr, 0, nullptr, 0, hkBitFieldBase_Members_hkBitFieldStorage, 1, nullptr, nullptr, 0, 0);
}
}   // namespace ns_init_hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass

// @f4 0x142afedf0
namespace ns_init_hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass {
extern unsigned char hkBitFieldBase_Members_hkOffsetBitFieldStorage[];
extern unsigned char hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass()
{
    hkClass_ctor(hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass, "hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, 24, 0, 0, 0, 0, hkBitFieldBase_Members_hkOffsetBitFieldStorage, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass

// @f4 0x142afee50
namespace ns_init_hkBitFieldClass {
extern unsigned char hkBitFieldClass[];
extern unsigned char hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hkBitFieldClass()
{
    hkClass_ctor(hkBitFieldClass, "hkBitField", hkBitFieldBasehkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}
}   // namespace ns_init_hkBitFieldClass

// @f4 0x142afeeb0
namespace ns_init_hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass {
extern unsigned char hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members[];
extern unsigned char hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass()
{
    hkClass_ctor(hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass, "hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, 24, 0, 0, 0, 0, hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass

// @f4 0x142afef10
namespace ns_init_hkOffsetBitFieldClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkOffsetBitFieldClass;
extern hkClass hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkOffsetBitField"); named like the bound hkClassInit_ siblings
void hkClassInit_hkOffsetBitField()
{
    hkClass_ctor(&hkOffsetBitFieldClass, "hkOffsetBitField", &hkBitFieldBasehkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass, 0x18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkOffsetBitFieldClass

// @f4 0x142afef70
namespace ns_init_hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass {
extern unsigned char hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members[];
extern unsigned char hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass()
{
    hkClass_ctor(hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass, "hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator", 0, 24, 0, 0, 0, 0, hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocator_typenameClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkOffsetBitFieldStoragehkArrayunsignedinthkContainerHeapAllocatorClass
