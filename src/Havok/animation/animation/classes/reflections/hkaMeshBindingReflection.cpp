// Functions of Havok/animation/animation/classes/reflections/hkaMeshBindingReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b39a0
namespace ns_finishLoadedObjecthkaMeshBindingMapping {
void finishLoadedObjecthkaMeshBindingMapping()
{
}
}   // namespace ns_finishLoadedObjecthkaMeshBindingMapping

// @f4 0x1419b39b0
namespace ns_cleanupLoadedObjecthkaMeshBindingMapping {
// src: PC_PDB_2019 0x1419b39b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class Unnamed;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b39b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1419b39b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_cleanupLoadedObjecthkaMeshBindingMapping

// @f4 0x1419b3a20
namespace ns_finishLoadedObjecthkaMeshBinding {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkaMeshBinding_ctor(void* apThis);

void finishLoadedObjecthkaMeshBinding(void* apThis)
{
	if (apThis)
		hkaMeshBinding_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkaMeshBinding

// @f4 0x1419b3a40
namespace ns_cleanupLoadedObjecthkaMeshBinding {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaMeshBinding(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaMeshBinding

// @f4 0x1419b3a50
namespace ns_getVtablehkaMeshBinding {
extern "C" void* hkaMeshBinding_ctor(void* object, int flags);  // src: PC_PDB_2019 0x141a69cc0

void* getVtablehkaMeshBinding()  // src: PC_PDB_2019 0x1419b3a50
{
    struct MeshBindingBuffer
    {
        void* vtablePtr;
        char reserved[0x40];
    };

    MeshBindingBuffer instance;
    hkaMeshBinding_ctor(&instance, 0);
    return instance.vtablePtr;
}
}   // namespace ns_getVtablehkaMeshBinding

// @f4 0x1419b3a80
namespace ns_hkaMeshBinding_Mapping_dtor {
// src: PC_PDB_2019 0x1419b3a80
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;

class Unnamed;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b3a80
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1419b3a80
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkaMeshBinding_Mapping_dtor

// @f4 0x1419b3b00
namespace ns_hkaMeshBinding_Mapping_operator_delete {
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

void hkaMeshBinding_Mapping_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkaMeshBinding_Mapping_operator_delete

// @f4 0x1419b3b40
namespace ns_hkaMeshBinding_Mapping_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkContainerAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
    static hkContainerAllocator& get();
};

extern hkContainerAllocator hkContainerHeapAllocator_s_alloc;
inline hkContainerAllocator& hkContainerAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;
};

struct hkArrayShort
{
    ~hkArrayShort()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerAllocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(short));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    short* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Mapping
{
    ~Mapping() {}
    void operator delete(void* p, size_t)
    {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
    hkArrayShort m_mapping;
    void* hkaMeshBinding_Mapping_scalar_deleting_dtor(uint32_t flags);
};

// src: PC_PDB_2019 0x1419b3b40
void* Mapping::hkaMeshBinding_Mapping_scalar_deleting_dtor(uint32_t flags)
{
    this->~Mapping();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hkaMeshBinding_Mapping_scalar_deleting_dtor

// @f4 0x142ae4ab0
namespace ns_init_hkaMeshBindingClass {
extern unsigned char hkaMeshBindingClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaMeshBindingClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaMeshBindingClass()
{
    hkClass_ctor(hkaMeshBindingClass, "hkaMeshBinding", hkReferencedObjectClass_2, 80, 0, 0, 0, 0, hkaMeshBindingClass_Members, 6, 0, 0, 0, 3);
}
}   // namespace ns_init_hkaMeshBindingClass

// @f4 0x142ae4b20
namespace ns_init_hkaMeshBindingMappingClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaMeshBindingMappingClass;
extern hkClassMember const hkaMeshBinding_MappingClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaMeshBindingMapping"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaMeshBindingMapping()
{
    hkClass_ctor(&hkaMeshBindingMappingClass, "hkaMeshBindingMapping", 0, 0x10, 0, 0, 0, 0, hkaMeshBinding_MappingClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaMeshBindingMappingClass

// @f4 0x142ae4b80
namespace ns_init_hkaMeshBindingTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkaMeshBinding_hkaMeshBindingReflection();
void finishLoadedObjecthkaMeshBinding();
void cleanupLoadedObjecthkaMeshBinding();

extern const char* hkaMeshBindingTypeInfo;
extern const char* hkaMeshBindingTypeInfo_m_scopedName;
extern void (*hkaMeshBindingTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkaMeshBindingTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkaMeshBindingTypeInfo_m_vtable;
extern uint64_t hkaMeshBindingTypeInfo_m_size;

void init_hkaMeshBindingTypeInfo()
{
    void* parent = getVtablehkaMeshBinding_hkaMeshBindingReflection();
    hkaMeshBindingTypeInfo_m_size = 0x50;
    hkaMeshBindingTypeInfo = "hkaMeshBinding";
    hkaMeshBindingTypeInfo_m_scopedName = "!hkaMeshBinding";
    hkaMeshBindingTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaMeshBinding;
    hkaMeshBindingTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaMeshBinding;
    hkaMeshBindingTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkaMeshBindingTypeInfo
