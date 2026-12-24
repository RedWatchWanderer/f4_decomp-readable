// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarSolidReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9af0
namespace ns_hkcdPlanarSolid_staticClass {
extern unsigned char hkcdPlanarSolidClass[];

void* hkcdPlanarSolid_staticClass()
{
    return hkcdPlanarSolidClass;
}
}   // namespace ns_hkcdPlanarSolid_staticClass

// @f4 0x141de9b00
namespace ns_hkcdPlanarSolid_NodeStorage_staticClass {
extern unsigned char hkcdPlanarSolidNodeStorageClass[];

void* hkcdPlanarSolid_NodeStorage_staticClass()
{
    return hkcdPlanarSolidNodeStorageClass;
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_staticClass

// @f4 0x141de9b10
namespace ns_hkcdPlanarSolid_Node_staticClass {
extern unsigned char hkcdPlanarSolidNodeClass[];

void* hkcdPlanarSolid_Node_staticClass()
{
    return hkcdPlanarSolidNodeClass;
}
}   // namespace ns_hkcdPlanarSolid_Node_staticClass

// @f4 0x141de9b20
namespace ns_finishLoadedObjecthkcdPlanarSolidNodeStorage {
extern uint8_t hkcdPlanarSolid_NodeStorage_vftable;

void finishLoadedObjecthkcdPlanarSolidNodeStorage(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkcdPlanarSolid_NodeStorage_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkcdPlanarSolidNodeStorage

// @f4 0x141de9b40
namespace ns_cleanupLoadedObjecthkcdPlanarSolidNodeStorage {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkcdPlanarSolidNodeStorage(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarSolidNodeStorage

// @f4 0x141de9b50
namespace ns_getVtablehkcdPlanarSolidNodeStorage {
extern unsigned char hkcdPlanarSolid_NodeStorage_vftable[];

void* getVtablehkcdPlanarSolidNodeStorage()
{
    return hkcdPlanarSolid_NodeStorage_vftable;
}
}   // namespace ns_getVtablehkcdPlanarSolidNodeStorage

// @f4 0x141de9b60
namespace ns_finishLoadedObjecthkcdPlanarSolidNode {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdPlanarSolidNode() {
}
}   // namespace ns_finishLoadedObjecthkcdPlanarSolidNode

// @f4 0x141de9b70
namespace ns_cleanupLoadedObjecthkcdPlanarSolidNode {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdPlanarSolidNode() {
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarSolidNode

// @f4 0x141de9b80
namespace ns_finishLoadedObjecthkcdPlanarSolid {
void hkcdPlanarSolid_ctor(void* object);

void finishLoadedObjecthkcdPlanarSolid(void* object)
{
    if (object != 0)
        hkcdPlanarSolid_ctor(object);
}
}   // namespace ns_finishLoadedObjecthkcdPlanarSolid

// @f4 0x141de9ba0
namespace ns_cleanupLoadedObjecthkcdPlanarSolid {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkcdPlanarSolid(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarSolid

// @f4 0x141de9bb0
namespace ns_getVtablehkcdPlanarSolid {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct Geometry
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void hkcdPlanarSolid_ctor(Geometry* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkcdPlanarSolid()
{
    hkFinishLoadedObjectFlag flag = {0};
    Geometry obj;
    hkcdPlanarSolid_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehkcdPlanarSolid

// @f4 0x141de9c50
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_dtor {
class hkcdPlanarSolid
{
public:
	struct Node
	{
		uint8_t raw[0x1C];
	};
};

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

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	~hkArray();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141de9c50
template <>
hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::~hkArray()
{
	clear();
	releaseMemory();
}
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_dtor

// @f4 0x141de9cc0
namespace ns_hkcdPlanarSolid_NodeStorage_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkcdPlanarSolid_NodeStorage_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkcdPlanarSolid_NodeStorage_dtor(Object* apArg1)
{
    apArg1->m0 = hkcdPlanarSolid_NodeStorage_vftable;
    int value = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value & 0x3fffffff) * 0x1c);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_dtor

// @f4 0x141de9d60
namespace ns_hkcdPlanarSolid_NodeStorage_operator_delete {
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

void hkcdPlanarSolid_NodeStorage_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_operator_delete

// @f4 0x141de9db0
namespace ns_hkcdPlanarSolid_NodeStorage_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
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
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkcdPlanarSolid_NodeStorage_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hkcdPlanarSolid_NodeStorage_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkcdPlanarSolid_NodeStorage_vftable;
    int value = (&apArg1->m1c)[0];
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value & 0x3fffffff) * 0x1c);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x28;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, value3);
    }
    return apArg1;
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_scalar_deleting_dtor

// @f4 0x141de9e60
namespace ns_hkArrayBase_hkcdPlanarSolid_Node_clearAndDeallocate {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h
// src: PC_PDB_2019 0x141de9e60 (void hkArrayBase<struct hkcdPlanarSolid::Node>::_clearAndDeallocate(class hkMemoryAllocator &))

class hkcdPlanarSolid
{
public:
    struct Node
    {
        uint8_t unknown000[0x1c];
    };
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    // src: PC_PDB_2019 0x14174c9b0 (hkMemoryAllocator::bufFree)
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        const int SIZE_ELEM = sizeof(T);
        int numBytes = getCapacity() * SIZE_ELEM;
        void* dataPtr = m_data;
        alloc.bufFree(dataPtr, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hkcdPlanarSolid::Node>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkcdPlanarSolid_Node_clearAndDeallocate

// @f4 0x141de9ed0
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141de9ed0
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

namespace hkcdPlanarSolid
{
	struct Node
	{
		char m_pad[28];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141de9ed0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142b01a90
namespace ns_init_hkcdPlanarSolidClass {
extern unsigned char hkcdPlanarSolidEnums[];
extern unsigned char hkcdPlanarSolid_Members[];
extern unsigned char hkcdPlanarEntityClass[];
extern unsigned char hkcdPlanarSolidClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarSolidClass()
{
    hkClass_ctor(hkcdPlanarSolidClass, "hkcdPlanarSolid", hkcdPlanarEntityClass, 48, 0, 0, hkcdPlanarSolidEnums, 1, hkcdPlanarSolid_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarSolidClass

// @f4 0x142b01b00
namespace ns_init_hkcdPlanarSolidNodeClass {
extern unsigned char hkcdPlanarSolid_NodeClass_Members[];
extern unsigned char hkcdPlanarSolidNodeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarSolidNodeClass()
{
    hkClass_ctor(hkcdPlanarSolidNodeClass, "hkcdPlanarSolidNode", 0, 28, 0, 0, 0, 0, hkcdPlanarSolid_NodeClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarSolidNodeClass

// @f4 0x142b01b60
namespace ns_init_hkcdPlanarSolidNodeStorageClass {
extern unsigned char hkcdPlanarSolid_NodeStorage_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdPlanarSolidNodeStorageClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarSolidNodeStorageClass()
{
    hkClass_ctor(hkcdPlanarSolidNodeStorageClass, "hkcdPlanarSolidNodeStorage", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkcdPlanarSolid_NodeStorage_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarSolidNodeStorageClass

// @f4 0x142b01bd0
namespace ns_init_hkcdPlanarSolidNodeStorageTypeInfo {
// Havok's run-time type information for one class: names, the post-load and clean-up callbacks, the vtable and the
// object size.
struct hkTypeInfo
{
	const char* m_typeName;
	const char* m_scopedName;
	void (*m_finishLoadedObjectFunction)();
	void (*m_cleanupLoadedObjectFunction)();
	const void* m_vtable;
	unsigned long long m_size;
};

extern hkTypeInfo hkcdPlanarSolidNodeStorageTypeInfo;

const void* getVtablehkcdPlanarSolidNodeStorage();
void finishLoadedObjecthkcdPlanarSolidNodeStorage();
void cleanupLoadedObjecthkcdPlanarSolidNodeStorage();

// Dynamic initialiser of the type information of hkcdPlanarSolid::NodeStorage.
void init_hkcdPlanarSolidNodeStorageTypeInfo()
{
	const void* vtable = getVtablehkcdPlanarSolidNodeStorage();
	hkcdPlanarSolidNodeStorageTypeInfo.m_typeName = "hkcdPlanarSolidNodeStorage";
	hkcdPlanarSolidNodeStorageTypeInfo.m_scopedName = "!hkcdPlanarSolid::NodeStorage";
	hkcdPlanarSolidNodeStorageTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarSolidNodeStorage;
	hkcdPlanarSolidNodeStorageTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarSolidNodeStorage;
	hkcdPlanarSolidNodeStorageTypeInfo.m_vtable = vtable;
	hkcdPlanarSolidNodeStorageTypeInfo.m_size = 0x28;
}
}   // namespace ns_init_hkcdPlanarSolidNodeStorageTypeInfo

// @f4 0x142b01c30
namespace ns_init_hkcdPlanarSolidTypeInfo {
extern const char* hkcdPlanarSolidTypeInfo;
extern const char* hkcdPlanarSolidTypeInfo_m_scopedName;
extern void* hkcdPlanarSolidTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarSolidTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarSolidTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarSolidTypeInfo_m_size;
void* getVtablehkcdPlanarSolid();
void finishLoadedObjecthkcdPlanarSolid(void* apObject);
void cleanupLoadedObjecthkcdPlanarSolid(void* apObject);

void init_hkcdPlanarSolidTypeInfo()
{
	void* pType = getVtablehkcdPlanarSolid();
	hkcdPlanarSolidTypeInfo = "hkcdPlanarSolid";
	hkcdPlanarSolidTypeInfo_m_scopedName = "!hkcdPlanarSolid";
	hkcdPlanarSolidTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarSolid;
	hkcdPlanarSolidTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarSolid;
	hkcdPlanarSolidTypeInfo_m_vtable = pType;
	hkcdPlanarSolidTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkcdPlanarSolidTypeInfo
