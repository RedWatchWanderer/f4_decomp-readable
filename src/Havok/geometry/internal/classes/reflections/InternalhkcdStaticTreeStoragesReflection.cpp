// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeStoragesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141a83b20
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage32 {
void finishLoadedObjecthkcdStaticTreeDynamicStorage32()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage32

// @f4 0x141a83b30
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage32 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a83b30)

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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage32

// @f4 0x141a83ba0
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage4 {
// src: PC_PDB_2019 0x141a83ba0
void finishLoadedObjecthkcdStaticTreeDynamicStorage4(void*, int) {}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage4

// @f4 0x141a83bb0
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage4 {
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
void cleanupLoadedObjecthkcdStaticTreeDynamicStorage4(ValueBuffer* buffer)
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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage4

// @f4 0x141a83c20
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage5 {
void finishLoadedObjecthkcdStaticTreeDynamicStorage5()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage5

// @f4 0x141a83c30
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage5 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void cleanupLoadedObjecthkcdStaticTreeDynamicStorage5(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage5

// @f4 0x141a83ca0
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage6 {
void finishLoadedObjecthkcdStaticTreeDynamicStorage6()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage6

// @f4 0x141a83cb0
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage6 {
// src: PC_PDB_2019 0x141a83cb0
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

struct Elem
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a83cb0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage6

// @f4 0x141a83d20
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4 {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4

// @f4 0x141a83d30
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4 {
// src: PC_PDB_2019 0x141a83d30

// Havok's container heap allocator. Only the block release entry (vtable +0x20)
// is used here; the earlier slots belong to the allocator's own interface.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, unsigned int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A growable array of 4-byte nodes; the top bit of the capacity word marks
// storage the array does not own.
struct hkArrayNode
{
    void* m_data;              // +0x00
    int m_size;                // +0x08
    int m_capacityAndFlags;    // +0x0c
};

void cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4(void* p)
{
    hkArrayNode* nodes = (hkArrayNode*)p;
    hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;

    nodes->m_size = 0;
    if (nodes->m_capacityAndFlags >= 0)
        allocator.blockFree(nodes->m_data, (nodes->m_capacityAndFlags & 0x3fffffff) * 4);
    nodes->m_data = 0;
    nodes->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4

// @f4 0x141a83da0
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5 {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5

// @f4 0x141a83db0
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5

// @f4 0x141a83e20
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6 {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6

// @f4 0x141a83e30
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkcdStaticTreeCodec3Axis6 {
    uint8_t m_xyz[3];    // 0
    uint8_t m_hiData;    // 3
    uint16_t m_loData;   // 4
};

template <typename T>
class hkArray {
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

namespace hkcdStaticTree {

template <typename Codec>
struct DynamicStorage {
    hkArray<Codec> m_nodes;  // 00
};

}

// cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6 (src: PC_PDB_2019 0x141a83e30):
// the reflection cleanup callback, which runs the object's destructor in place.
void cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_InternalhkcdStaticTreeStoragesReflection(void* p)
{
    static_cast<hkcdStaticTree::DynamicStorage<hkcdStaticTreeCodec3Axis6>*>(p)->~DynamicStorage();
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6

// @f4 0x141a83ea0
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw

// @f4 0x141a83eb0
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw {
// src: PC_PDB_2019 0x140060630 (twin 0x141a83eb0)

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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw

// @f4 0x141a83fd0
namespace ns_hkcdStaticTree_DynamicStorage32_operator_delete {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkcdStaticTree_DynamicStorage32_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkcdStaticTree_DynamicStorage32_operator_delete

// @f4 0x142ae8c90
namespace ns_init_hkcdStaticTreeDynamicStorage32Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage32Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage32"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage32()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage32Class, "hkcdStaticTreeDynamicStorage32", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStorage32Class

// @f4 0x142ae8cf0
namespace ns_init_hkcdStaticTreeDynamicStorage4Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage4Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage4"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage4()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage4Class, "hkcdStaticTreeDynamicStorage4", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStorage4Class

// @f4 0x142ae8d50
namespace ns_init_hkcdStaticTreeDynamicStorage5Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage5Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage5()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage5Class, "hkcdStaticTreeDynamicStorage5", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStorage5Class

// @f4 0x142ae8db0
namespace ns_init_hkcdStaticTreeDynamicStorage6Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage6Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage6"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage6()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage6Class, "hkcdStaticTreeDynamicStorage6", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStorage6Class

// @f4 0x142ae8e10
namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class {
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4_typenameClass_Members[];
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class()
{
    hkClass_ctor(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4", 0, 16, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class

// @f4 0x142ae8e70
namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class {
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5_typenameClass_Members[];
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class()
{
    hkClass_ctor(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5", 0, 16, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class

// @f4 0x142ae8ed0
namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class {
// init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class: static initialiser for the reflection class record of string_1877.

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_typenameClass_Members[];
extern const char string_1877[];
extern hkClassRecord hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class;

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class, string_1877, 0, 0x10, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class

// @f4 0x142ae8f30
namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass {
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw_typenameClass_Members[];
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass()
{
    hkClass_ctor(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw", 0, 16, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass
