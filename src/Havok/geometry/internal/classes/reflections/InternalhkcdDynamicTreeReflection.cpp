// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141a5e840
namespace ns_finishLoadedObjecthkcdDynamicTreeDefaultTree32Storage {
void finishLoadedObjecthkcdDynamicTreeDefaultTree32Storage()
{
}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeDefaultTree32Storage

// @f4 0x141a5e850
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultTree32Storage {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5e850)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultTree32Storage

// @f4 0x141a5e8c0
namespace ns_finishLoadedObjecthkcdDynamicTreeDefaultTree48Storage {
void finishLoadedObjecthkcdDynamicTreeDefaultTree48Storage()
{
}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeDefaultTree48Storage

// @f4 0x141a5e8d0
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultTree48Storage {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a5e8d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultTree48Storage

// @f4 0x141a5e940
namespace ns_finishLoadedObjecthkcdDynamicTreeDefaultTreeInt16Storage {
void finishLoadedObjecthkcdDynamicTreeDefaultTreeInt16Storage()
{
}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeDefaultTreeInt16Storage

// @f4 0x141a5e950
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultTreeInt16Storage {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5e950)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultTreeInt16Storage

// @f4 0x141a5e9c0
namespace ns_finishLoadedObjecthkcdDynamicTreeDefaultTreePtrStorage {
// src: PC_PDB_2019 0x141a5e9c0
class hkBaseObject {
public:
    virtual void finishLoadedObjecthkcdDynamicTreeDefaultTreePtrStorage();
};

void hkBaseObject::finishLoadedObjecthkcdDynamicTreeDefaultTreePtrStorage() {}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeDefaultTreePtrStorage

// @f4 0x141a5e9d0
namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultTreePtrStorage {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5e9d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeDefaultTreePtrStorage

// @f4 0x141a5ea40
namespace ns_finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16 {
void finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16()
{
}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16

// @f4 0x141a5ea50
namespace ns_cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ea50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16

// @f4 0x141a5eac0
namespace ns_finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32 {
void finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32()
{
}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32

// @f4 0x141a5ead0
namespace ns_cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a5ead0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32

// @f4 0x141a5eb40
namespace ns_finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16 {
// src: PC_PDB_2019 0x141a5eb40
// Havok reflection "finish loaded object" hook for the dynamic tree storage
// type. The reflection metadata needs no post-load fixup for this type, so
// the body is intentionally empty.
void finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16(
    void* p, void* finishing)
{
}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16

// @f4 0x141a5eb50
namespace ns_cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5eb50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16

// @f4 0x141a5ebc0
namespace ns_finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr {
// src: PC_PDB_2019 0x141a5ebc0
// Havok reflection "finish loaded object" hook for the dynamic tree storage
// type. The reflection metadata needs no post-load fixup for this type, so
// the body is intentionally empty.
void finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr(
    void* p, void* finishing)
{
}
}   // namespace ns_finishLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr

// @f4 0x141a5ebd0
namespace ns_cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ebd0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_cleanupLoadedObjecthkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr

// @f4 0x141a5ed90
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_CodecInt16_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ed90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_CodecInt16_dtor

// @f4 0x141a5edf0
namespace ns_hkcdDynamicTree_DynamicStorage_dtor_CodecInt16 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5edf0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdDynamicTree_DynamicStorage_dtor_CodecInt16

// @f4 0x141a5ee50
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorageInt16_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ee50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorageInt16_dtor

// @f4 0x141a5eeb0
namespace ns_hkArray_hkcdDynamicTree_CodecInt16_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5eeb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_hkcdDynamicTree_CodecInt16_hkContainerHeapAllocator_dtor

// @f4 0x141a5ef20
namespace ns_hkcdDynamicTree_DefaultTree48Storage_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141a5ef20)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkcdDynamicTree_DefaultTree48Storage_dtor

// @f4 0x141a5ef80
namespace ns_hkcdDynamicTree_DefaultTreeInt16Storage_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5ef80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdDynamicTree_DefaultTreeInt16Storage_dtor

// @f4 0x141a5efe0
namespace ns_hkcdDynamicTree_DefaultTreePtrStorage_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5efe0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkcdDynamicTree_DefaultTreePtrStorage_dtor

// @f4 0x141a5f040
namespace ns_hkcdDynamicTree_DynamicStorageInt16_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f040)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdDynamicTree_DynamicStorageInt16_dtor

// @f4 0x141a5f120
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_operator_delete

// @f4 0x141a5f160
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage32_operator_delete

// @f4 0x141a5f1a0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorageInt16_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorageInt16_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorageInt16_operator_delete

// @f4 0x141a5f1e0
namespace ns_hkcdDynamicTree_DefaultTree32Storage_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_DefaultTree32Storage_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hkcdDynamicTree_DefaultTree32Storage_operator_delete

// @f4 0x141a5f220
namespace ns_hkcdDynamicTree_DefaultTree48Storage_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_DefaultTree48Storage_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hkcdDynamicTree_DefaultTree48Storage_operator_delete

// @f4 0x141a5f260
namespace ns_hkcdDynamicTree_DefaultTreeInt16Storage_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_DefaultTreeInt16Storage_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hkcdDynamicTree_DefaultTreeInt16Storage_operator_delete

// @f4 0x141a5f2a0
namespace ns_hkcdDynamicTree_DefaultTreePtrStorage_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hkcdDynamicTree_DefaultTreePtrStorage_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hkcdDynamicTree_DefaultTreePtrStorage_operator_delete

// @f4 0x141a5f2e0
namespace ns_hkcdDynamicTree_Tree_scalar_deleting_dtor_DynamicStorage16 {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_Tree_scalar_deleting_dtor_DynamicStorage16

// @f4 0x141a5f360
namespace ns_hkcdDynamicTree_Tree_scalar_deleting_dtor_DynamicStorage32 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkcdDynamicTree_Tree_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x28);
    }
    return apArg1;
}
}   // namespace ns_hkcdDynamicTree_Tree_scalar_deleting_dtor_DynamicStorage32

// @f4 0x141a5f3e0
namespace ns_hkcdDynamicTree_Tree_scalar_deleting_dtor_DynamicStorageInt16 {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_Tree_scalar_deleting_dtor_DynamicStorageInt16

// @f4 0x141a5f460
namespace ns_hkcdDynamicTree_DefaultTree32Storage_scalar_deleting_dtor {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DefaultTree32Storage_scalar_deleting_dtor

// @f4 0x141a5f4e0
namespace ns_hkcdDynamicTree_DefaultTree48Storage_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141a5f4e0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern int hkMemoryRouter_s_memoryRouter;
extern char hkContainerHeapAllocator_s_alloc[];

class GlobalAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, unsigned int size);
};

class RouterAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    RouterAllocator* m_allocator;
};

class TreeElement {
public:
    char m_pad[0x30];
};

class ElementArray {
public:
    TreeElement* m_data;
    int m_size;
    int m_capacityAndFlags;

    void ClearAndDeallocate();
};

inline void ElementArray::ClearAndDeallocate() {
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        GlobalAllocator* allocator = reinterpret_cast<GlobalAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(m_data,
            (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(TreeElement)));
    }
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}

class Storage {
public:
    ElementArray m_nodes;
    char m_rest[0x18];
};

void* hkcdDynamicTree_DefaultTree48Storage_scalar_deleting_dtor(Storage* self, unsigned int flags) {
    self->m_nodes.ClearAndDeallocate();
    if (flags & 1) {
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_allocator->Free(self, static_cast<unsigned int>(sizeof(Storage)));
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DefaultTree48Storage_scalar_deleting_dtor

// @f4 0x141a5f560
namespace ns_hkcdDynamicTree_DefaultTreeInt16Storage_scalar_deleting_dtor {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DefaultTreeInt16Storage_scalar_deleting_dtor

// @f4 0x141a5f5e0
namespace ns_hkcdDynamicTree_DefaultTreePtrStorage_scalar_deleting_dtor {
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
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(64)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_DefaultTreePtrStorage_scalar_deleting_dtor

// @f4 0x141a5f660
namespace ns_hkArrayBase_hkcdDynamicTree_CodecInt16_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a5f660)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecInt16_clearAndDeallocate

// @f4 0x141a5f6d0
namespace ns_hkArray_clearAndDeallocate_CodecInt16 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f6d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_clearAndDeallocate_CodecInt16

// @f4 0x142ae76f0
namespace ns_init_hkcdDynamicTreeDefaultTree32StorageClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDefaultTree32StorageClass;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTree32Storage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTree32Storage()
{
    hkClass_ctor(&hkcdDynamicTreeDefaultTree32StorageClass, "hkcdDynamicTreeDefaultTree32Storage", &hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDefaultTree32StorageClass

// @f4 0x142ae7750
namespace ns_init_hkcdDynamicTreeDefaultTree48StorageClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDefaultTree48StorageClass;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTree48Storage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTree48Storage()
{
    hkClass_ctor(&hkcdDynamicTreeDefaultTree48StorageClass, "hkcdDynamicTreeDefaultTree48Storage", &hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDefaultTree48StorageClass

// @f4 0x142ae77b0
namespace ns_init_hkcdDynamicTreeDefaultTreeInt16StorageClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDefaultTreeInt16StorageClass;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTreeInt16Storage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTreeInt16Storage()
{
    hkClass_ctor(&hkcdDynamicTreeDefaultTreeInt16StorageClass, "hkcdDynamicTreeDefaultTreeInt16Storage", &hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDefaultTreeInt16StorageClass

// @f4 0x142ae7810
namespace ns_init_hkcdDynamicTreeDefaultTreePtrStorageClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeDefaultTreePtrStorageClass;
extern const hkClass hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeDefaultTreePtrStorage"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeDefaultTreePtrStorage()
{
    hkClass_ctor(&hkcdDynamicTreeDefaultTreePtrStorageClass, "hkcdDynamicTreeDefaultTreePtrStorage", &hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass, 0x28, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeDefaultTreePtrStorageClass

// @f4 0x142ae7870
namespace ns_init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class[];
extern const char str_hkcdDynamicTreeTreehkcdDynamicTreeDynami[];
extern unsigned char hkcdDynamicTreeDynamicStorage16Class[];
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16_typenameClass_Members[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class()
{
    hkClass_ctor(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class, str_hkcdDynamicTreeTreehkcdDynamicTreeDynami, hkcdDynamicTreeDynamicStorage16Class, 40,
                  0, 0, 0, 0, hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16_typenameClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage16Class

// @f4 0x142ae78e0
namespace ns_init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class {
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32_typenameClass_Members[];
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class[];
extern unsigned char hkcdDynamicTreeDynamicStorage32Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class()
{
    hkClass_ctor(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class, "hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32", hkcdDynamicTreeDynamicStorage32Class, 40, 0, 0, 0, 0, hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32_typenameClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorage32Class

// @f4 0x142ae7950
namespace ns_init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class {
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16_typenameClass_Members[];
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class[];
extern unsigned char hkcdDynamicTreeDynamicStorageInt16Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class()
{
    hkClass_ctor(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class, "hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16", hkcdDynamicTreeDynamicStorageInt16Class, 40, 0, 0, 0, 0, hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16_typenameClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStorageInt16Class

// @f4 0x142ae79c0
namespace ns_init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass {
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr_typenameClass_Members[];
extern unsigned char hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass[];
extern unsigned char hkcdDynamicTreeDynamicStoragePtrClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass()
{
    hkClass_ctor(hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass, "hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr", hkcdDynamicTreeDynamicStoragePtrClass, 40, 0, 0, 0, 0, hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtr_typenameClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeTreehkcdDynamicTreeDynamicStoragePtrClass
