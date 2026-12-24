// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkDriverInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1419b5830
namespace ns_finishLoadedObjecthkbHandIkDriverInfoHand {
// addr: 0x1419b5830
// src: RTTI

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* p);

void finishLoadedObjecthkbHandIkDriverInfoHand(void* obj)
{
    if (obj != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((uint8_t*)obj + 0x58);
}
}   // namespace ns_finishLoadedObjecthkbHandIkDriverInfoHand

// @f4 0x1419b5850
namespace ns_cleanupLoadedObjecthkbHandIkDriverInfoHand {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkbHandIkDriverInfoHand(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m58);
}
}   // namespace ns_cleanupLoadedObjecthkbHandIkDriverInfoHand

// @f4 0x1419b5860
namespace ns_finishLoadedObjecthkbHandIkDriverInfo {
extern uint8_t hkbHandIkDriverInfo_vftable;

void finishLoadedObjecthkbHandIkDriverInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbHandIkDriverInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbHandIkDriverInfo

// @f4 0x1419b5880
namespace ns_cleanupLoadedObjecthkbHandIkDriverInfo {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbHandIkDriverInfo(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbHandIkDriverInfo

// @f4 0x1419b5890
namespace ns_getVtablehkbHandIkDriverInfo {
extern unsigned char hkbHandIkDriverInfo_vftable[];

void* getVtablehkbHandIkDriverInfo()
{
    return hkbHandIkDriverInfo_vftable;
}
}   // namespace ns_getVtablehkbHandIkDriverInfo

// @f4 0x1419b58a0
namespace ns_hkArrayUtil_destruct_hkbHandIkDriverInfo_Hand {
void hkStringPtr_dtor(void* entry);

struct Object {
    char unk00[0x60];
};

struct Table {
    char unk00[0x58];
    Object entries[1];
};

void hkArrayUtil_destruct_hkbHandIkDriverInfo_Hand(Table* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&table->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkbHandIkDriverInfo_Hand

// @f4 0x1419b5910
namespace ns_hkbHandIkDriverInfo_Hand_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbHandIkDriverInfo_Hand_ctor(Object* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m58);
    return apArg1;
}
}   // namespace ns_hkbHandIkDriverInfo_Hand_ctor_hkFinishLoadedObjectFlag

// @f4 0x1419b5940
namespace ns_hkArray_hkbHandIkDriverInfo_Hand_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1419b5940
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

namespace hkbHandIkDriverInfo
{
	struct Hand
	{
	public:
		char m_head[88];
		hkStringPtr m_member;

		~Hand() {}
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

// src: PC_PDB_2019 0x1419b5940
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
template hkArray<hkbHandIkDriverInfo::Hand, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbHandIkDriverInfo_Hand_hkContainerHeapAllocator_dtor

// @f4 0x1419b5ab0
namespace ns_hkbHandIkDriverInfo_Hand_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbHandIkDriverInfo_Hand_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace ns_hkbHandIkDriverInfo_Hand_operator_delete

// @f4 0x1419b5af0
namespace ns_hkbHandIkDriverInfo_operator_delete {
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

void hkbHandIkDriverInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbHandIkDriverInfo_operator_delete

// @f4 0x1419b5b40
namespace ns_hkbHandIkDriverInfo_Hand_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void* arg);

struct TaskData
{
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
    void* threadState;
};

struct Dispatcher
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* data, uint32_t size);
};

struct ThreadContext
{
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
    Dispatcher* dispatcher;
};

TaskData* hkbHandIkDriverInfo_Hand_scalar_deleting_dtor(TaskData* task, uint32_t flags)
{
    hkStringPtr_dtor(&task->threadState);

    if ((flags & 1) != 0 && task != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Dispatcher* dispatcher = context->dispatcher;
        dispatcher->unk10(task, 0x60);
    }

    return task;
}
}   // namespace ns_hkbHandIkDriverInfo_Hand_scalar_deleting_dtor

// @f4 0x1419b5b90
namespace ns_hkbHandIkDriverInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbHandIkDriverInfo_dtor(void* self);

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
    hkbHandIkDriverInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbHandIkDriverInfo_scalar_deleting_dtor

// @f4 0x1419b5bf0
namespace ns_hkArrayBase_hkbHandIkDriverInfo_Hand_clearAndDeallocate {
// src: PC_PDB_2019 0x1419b5bf0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkbHandIkDriverInfo
{
	struct Hand
	{
		char m_pad[0x58];
		hkStringPtr m_str;

		~Hand() {}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1419b5bf0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<hkbHandIkDriverInfo::Hand>;
}   // namespace ns_hkArrayBase_hkbHandIkDriverInfo_Hand_clearAndDeallocate

// @f4 0x1419b5c80
namespace ns_hkArrayBase_hkbHandIkDriverInfo_Hand_clear {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkStringPtr
{
    uint8_t unknown000[8];
    ~hkStringPtr();
};

namespace hkbHandIkDriverInfo
{
    struct Hand
    {
        uint8_t unknown000[0x58];
        hkStringPtr unknown058;
    };
}

template <class T>
class hkArrayBase
{
public:
    T* data;
    int count;
};

void hkArrayBase_hkbHandIkDriverInfo_Hand_clear(hkArrayBase<hkbHandIkDriverInfo::Hand>* object)
{
    hkbHandIkDriverInfo::Hand* items = object->data;
    for (int index = object->count - 1; index >= 0; --index)
        items[index].unknown058.~hkStringPtr();
    object->count = 0;
}
}   // namespace ns_hkArrayBase_hkbHandIkDriverInfo_Hand_clear

// @f4 0x1419b5ce0
namespace ns_hkArray_clearAndDeallocate_hkbHandIkDriverInfo {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern void* hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator
{
};

class hkStringPtr
{
public:
    ~hkStringPtr();

private:
    const char* m_string;
};

namespace hkbHandIkDriverInfo
{
    struct Hand
    {
        __m128 m_v0;
        __m128 m_v1;
        __m128 m_v2;
        __m128 m_v3;
        __m128 m_v4;
        unsigned __int64 m_handIndex;
        hkStringPtr m_boneName;
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1419b5ce0
template <>
void hkArray<hkbHandIkDriverInfo::Hand, hkContainerHeapAllocator>::clearAndDeallocate()
{
    hkbHandIkDriverInfo::Hand* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
    {
        data[i].m_boneName.~hkStringPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        int cap = (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkbHandIkDriverInfo::Hand));
        reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap);
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbHandIkDriverInfo

// @f4 0x142ae5620
namespace ns_init_hkbHandIkDriverInfoClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbHandIkDriverInfoClass;
extern const hkClass hkReferencedObjectClass_2;
extern hkClassMember const hkbHandIkDriverInfoClass_Members[];
extern unsigned char const hkbHandIkDriverInfo_Default[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbHandIkDriverInfo"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbHandIkDriverInfo()
{
    hkClass_ctor(&hkbHandIkDriverInfoClass, "hkbHandIkDriverInfo", &hkReferencedObjectClass_2, 0x28, 0, 0,
                  0, 0, hkbHandIkDriverInfoClass_Members, 2, hkbHandIkDriverInfo_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbHandIkDriverInfoClass

// @f4 0x142ae5690
namespace ns_init_hkbHandIkDriverInfoClass_Members {
extern uint64_t hkbBlendCurveUtilsBlendCurveEnum;
extern uint64_t hkbHandIkDriverInfoClass_Members_1_m_enum;

void init_hkbHandIkDriverInfoClass_Members()
{
    hkbHandIkDriverInfoClass_Members_1_m_enum = hkbBlendCurveUtilsBlendCurveEnum;
}
}   // namespace ns_init_hkbHandIkDriverInfoClass_Members

// @f4 0x142ae56a0
namespace ns_init_hkbHandIkDriverInfoHandClass {
extern unsigned char hkbHandIkDriverInfo_HandClass_Members[];
extern const char hkbHandIkDriverInfoHand_Default[];
extern unsigned char hkbHandIkDriverInfoHandClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbHandIkDriverInfoHandClass()
{
    hkClass_ctor(hkbHandIkDriverInfoHandClass, "hkbHandIkDriverInfoHand", 0, 96, 0, 0, 0, 0, hkbHandIkDriverInfo_HandClass_Members, 14, hkbHandIkDriverInfoHand_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbHandIkDriverInfoHandClass

// @f4 0x142ae5710
namespace ns_init_hkbHandIkDriverInfoTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbHandIkDriverInfo();
void finishLoadedObjecthkbHandIkDriverInfo();
void cleanupLoadedObjecthkbHandIkDriverInfo();

extern const char* hkbHandIkDriverInfoTypeInfo;
extern const char* hkbHandIkDriverInfoTypeInfo_m_scopedName;
extern void (*hkbHandIkDriverInfoTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbHandIkDriverInfoTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbHandIkDriverInfoTypeInfo_m_vtable;
extern uint64_t hkbHandIkDriverInfoTypeInfo_m_size;

void init_hkbHandIkDriverInfoTypeInfo()
{
    void* parent = getVtablehkbHandIkDriverInfo();
    hkbHandIkDriverInfoTypeInfo_m_size = 0x28;
    hkbHandIkDriverInfoTypeInfo = "hkbHandIkDriverInfo";
    hkbHandIkDriverInfoTypeInfo_m_scopedName = "!hkbHandIkDriverInfo";
    hkbHandIkDriverInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHandIkDriverInfo;
    hkbHandIkDriverInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHandIkDriverInfo;
    hkbHandIkDriverInfoTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbHandIkDriverInfoTypeInfo
