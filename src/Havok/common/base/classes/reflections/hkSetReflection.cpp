// Functions of Havok/common/base/classes/reflections/hkSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de7a80
namespace ns_finishLoadedObjecthkIntRealPair {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkIntRealPair() {
}
}   // namespace ns_finishLoadedObjecthkIntRealPair

// @f4 0x141de7a90
namespace ns_cleanupLoadedObjecthkIntRealPair {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkIntRealPair() {
}
}   // namespace ns_cleanupLoadedObjecthkIntRealPair

// @f4 0x141de7aa0
namespace ns_finishLoadedObjecthkSetIntFloatPair {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetIntFloatPair() {
}
}   // namespace ns_finishLoadedObjecthkSetIntFloatPair

// @f4 0x141de7ab0
namespace ns_cleanupLoadedObjecthkSetIntFloatPair {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7ab0)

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
}   // namespace ns_cleanupLoadedObjecthkSetIntFloatPair

// @f4 0x141de7b20
namespace ns_finishLoadedObjecthkSetUint32 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetUint32() {
}
}   // namespace ns_finishLoadedObjecthkSetUint32

// @f4 0x141de7b30
namespace ns_cleanupLoadedObjecthkSetUint32 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkSetUint32 {
    uint32_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int32_t>(sizeof(uint32_t)));
        }
        m_data = nullptr;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000);
    }

    ~hkSetUint32() {
        clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    }
};

// src: PC_PDB_2019 0x141de7b30
void cleanupLoadedObjecthkSetUint32(void* p) {
    static_cast<hkSetUint32*>(p)->~hkSetUint32();
}
}   // namespace ns_cleanupLoadedObjecthkSetUint32

// @f4 0x141de7ba0
namespace ns_finishLoadedObjecthkSetUint64 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetUint64() {
}
}   // namespace ns_finishLoadedObjecthkSetUint64

// @f4 0x141de7bb0
namespace ns_cleanupLoadedObjecthkSetUint64 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7bb0)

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
}   // namespace ns_cleanupLoadedObjecthkSetUint64

// @f4 0x141de7c20
namespace ns_finishLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair() {
}
}   // namespace ns_finishLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair

// @f4 0x141de7c30
namespace ns_cleanupLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7c30)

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
}   // namespace ns_cleanupLoadedObjecthkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair

// @f4 0x141de7ca0
namespace ns_finishLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint() {
}
}   // namespace ns_finishLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint

// @f4 0x141de7cb0
namespace ns_cleanupLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7cb0)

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
}   // namespace ns_cleanupLoadedObjecthkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint

// @f4 0x141de7d20
namespace ns_finishLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong() {
}
}   // namespace ns_finishLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong

// @f4 0x141de7d30
namespace ns_cleanupLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7d30)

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
}   // namespace ns_cleanupLoadedObjecthkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong

// @f4 0x141de7e50
namespace ns_hkArray_hkIntRealPair_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7e50)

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
}   // namespace ns_hkArray_hkIntRealPair_hkContainerHeapAllocator_dtor

// @f4 0x141de7ec0
namespace ns_hkSet_dtor_hkSetReflection {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7ec0)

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
}   // namespace ns_hkSet_dtor_hkSetReflection

// @f4 0x141de7f20
namespace ns_hkSet_dtor_hkSetReflection_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7f20)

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
}   // namespace ns_hkSet_dtor_hkSetReflection_2

// @f4 0x141de7f80
namespace ns_hkSet_dtor_hkSetReflection_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x141de7f80)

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
}   // namespace ns_hkSet_dtor_hkSetReflection_3

// @f4 0x141de7fe0
namespace ns_hkSetIntFloatPair_dtor {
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
struct hkIntFloatPair { int m_key; float m_value; };
class hkSetIntFloatPair {
public:
    ~hkSetIntFloatPair();
    hkArray<hkIntFloatPair, hkContainerHeapAllocator> m_elem;   // 00
    int m_numElems;                                              // 10
};

// src: PC_PDB_2019 0x141de7fe0
hkSetIntFloatPair::~hkSetIntFloatPair() {
}
}   // namespace ns_hkSetIntFloatPair_dtor

// @f4 0x141de8040
namespace ns_hkSetUint32_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141de8040)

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
}   // namespace ns_hkSetUint32_dtor

// @f4 0x141de80a0
namespace ns_hkSetUint64_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141de80a0)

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
}   // namespace ns_hkSetUint64_dtor

// @f4 0x141de8170
namespace ns_hkSet_operator_delete_hkSetReflection {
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

void hkSet_operator_delete_hkSetReflection(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSet_operator_delete_hkSetReflection

// @f4 0x141de81b0
namespace ns_hkSet_operator_delete_hkSetReflection_2 {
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

void hkSet_operator_delete_hkSetReflection_2(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSet_operator_delete_hkSetReflection_2

// @f4 0x141de81f0
namespace ns_hkSet_operator_delete_hkSetReflection_3 {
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

void hkSet_operator_delete_hkSetReflection_3(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSet_operator_delete_hkSetReflection_3

// @f4 0x141de8230
namespace ns_hkSetIntFloatPair_operator_delete {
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

void hkSetIntFloatPair_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSetIntFloatPair_operator_delete

// @f4 0x141de8270
namespace ns_hkSetUint32_operator_delete {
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

void hkSetUint32_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSetUint32_operator_delete

// @f4 0x141de82b0
namespace ns_hkSetUint64_operator_delete {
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

void hkSetUint64_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSetUint64_operator_delete

// @f4 0x141de82f0
namespace ns_hkSet_scalar_deleting_dtor_hkSetReflection {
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
}   // namespace ns_hkSet_scalar_deleting_dtor_hkSetReflection

// @f4 0x141de8370
namespace ns_hkSet_scalar_deleting_dtor_hkSetReflection_2 {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkSet_scalar_deleting_dtor_hkSetReflection_2

// @f4 0x141de83f0
namespace ns_hkSet_scalar_deleting_dtor_hkSetReflection_3 {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkSet_scalar_deleting_dtor_hkSetReflection_3

// @f4 0x141de8470
namespace ns_hkSetIntFloatPair_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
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

template <typename T, typename Allocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    ~hkArray() {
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

struct hkIntRealPair {
    int m_key;
    float m_value;
};
template <typename T>
struct hkMapOperations {
};

template <typename T, typename Allocator, typename Ops>
class hkSet {
public:
    hkArray<T, Allocator> m_elem;   // 00
    int m_numElems;                 // 10
};

class hkSetIntFloatPair : public hkSet<hkIntRealPair, hkContainerHeapAllocator, hkMapOperations<hkIntRealPair> > {
public:
    static void operator delete(void* p, size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(nbytes)); }
    void* hkSetIntFloatPair_scalar_deleting_dtor(unsigned int auiFlags);   // hkSetIntFloatPair::`scalar deleting destructor'
};

// hkSetIntFloatPair's scalar deleting destructor.
void* hkSetIntFloatPair::hkSetIntFloatPair_scalar_deleting_dtor(unsigned int auiFlags) {
    this->~hkSetIntFloatPair();
    if (auiFlags & 1)
        hkSetIntFloatPair::operator delete(this, sizeof(hkSetIntFloatPair));
    return this;
}
}   // namespace ns_hkSetIntFloatPair_scalar_deleting_dtor

// @f4 0x141de84f0
namespace ns_hkSetUint32_scalar_deleting_dtor {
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
}   // namespace ns_hkSetUint32_scalar_deleting_dtor

// @f4 0x141de8570
namespace ns_hkSetUint64_scalar_deleting_dtor {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(8)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkSetUint64_scalar_deleting_dtor

// @f4 0x141de85f0
namespace ns_hkArrayBase_hkIntRealPair_clearAndDeallocate {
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

void hkArrayBase_hkIntRealPair_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkIntRealPair_clearAndDeallocate

// @f4 0x141de8660
namespace ns_hkArray_hkIntRealPair_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141de8660)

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
}   // namespace ns_hkArray_hkIntRealPair_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142b00010
namespace ns_init_hkIntRealPairClass {
extern const char hkIntRealPairClass_Members[];
extern unsigned char hkIntRealPairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkIntRealPairClass()
{
    hkClass_ctor(hkIntRealPairClass, "hkIntRealPair", 0, 8, 0, 0, 0, 0, hkIntRealPairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkIntRealPairClass

// @f4 0x142b00070
namespace ns_init_hkSetIntFloatPairClass {
// Havok 2014.1.0 SDK: hkClass::hkClass, Common/Base/Reflection/hkClass.h (constructor parameter list).
void hkClass_ctor(void* classObject, const char* className, const void* parentClass, int objectSizeInBytes,
                   const void* implementedInterfaces, int numImplementedInterfaces, const void* declaredEnums,
                   int numDeclaredEnums, const void* declaredMembers, int numDeclaredMembers, const void* defaults,
                   const void* attributes, uint32_t flags, uint32_t version);

extern char hkSetIntFloatPairClass;
extern char hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass;

void init_hkSetIntFloatPairClass() {
    hkClass_ctor(&hkSetIntFloatPairClass, "hkSetIntFloatPair", &hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass, 0x18, nullptr, 0, nullptr, 0, nullptr, 0,
                  nullptr, nullptr, 0, 0);
}
}   // namespace ns_init_hkSetIntFloatPairClass

// @f4 0x142b000d0
namespace ns_init_hkSetUint32Class {
extern unsigned char hkSetUint32Class[];
extern unsigned char hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkSetUint32Class()
{
    hkClass_ctor(hkSetUint32Class, "hkSetUint32", hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkSetUint32Class

// @f4 0x142b00130
namespace ns_init_hkSetUint64Class {
extern unsigned char hkSetUint64Class[];
extern unsigned char hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkSetUint64Class()
{
    hkClass_ctor(hkSetUint64Class, "hkSetUint64", hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkSetUint64Class

// @f4 0x142b00190
namespace ns_init_hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass {
extern unsigned char hkSet_Members_2[];
extern unsigned char hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass()
{
    hkClass_ctor(hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass, "hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPair", 0, 24, 0, 0, 0, 0, hkSet_Members_2, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkSethkIntRealPairhkContainerHeapAllocatorhkMapOperationshkIntRealPairClass

// @f4 0x142b001f0
namespace ns_init_hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass {
extern unsigned char hkSet_Members_3[];
extern unsigned char hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass()
{
    hkClass_ctor(hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass, "hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedint", 0, 24, 0, 0, 0, 0, hkSet_Members_3, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkSetunsignedinthkContainerHeapAllocatorhkMapOperationsunsignedintClass

// @f4 0x142b00250
namespace ns_init_hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass {
extern unsigned char hkSet_Members[];
extern unsigned char hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass()
{
    hkClass_ctor(hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass, "hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglong", 0, 24, 0, 0, 0, 0, hkSet_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkSetunsignedlonglonghkContainerHeapAllocatorhkMapOperationsunsignedlonglongClass
