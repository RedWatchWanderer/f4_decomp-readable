// Functions of Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de1d60
namespace ns_finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData() {
}
}   // namespace ns_finishLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData

// @f4 0x141de1d70
namespace ns_cleanupLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData() {
}
}   // namespace ns_cleanupLoadedObjecthkbEvaluateExpressionModifierInternalExpressionData

// @f4 0x141de1da0
namespace ns_cleanupLoadedObjecthkbEvaluateExpressionModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEvaluateExpressionModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEvaluateExpressionModifier

// @f4 0x141de1db0
namespace ns_getVtablehkbEvaluateExpressionModifier {
// src: REASONED 0x141de1db0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbEvaluateExpressionModifier
{
public:
    hkbEvaluateExpressionModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbEvaluateExpressionModifierName()
{
    hkbEvaluateExpressionModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace ns_getVtablehkbEvaluateExpressionModifier

// @f4 0x141de1e00
namespace ns_cleanupLoadedObjecthkbExpressionData {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkbExpressionData(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkbExpressionData

// @f4 0x141de1e10
namespace ns_finishLoadedObjecthkbExpressionDataArray {
extern uint8_t hkbExpressionDataArray_vftable;

void finishLoadedObjecthkbExpressionDataArray(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbExpressionDataArray_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbExpressionDataArray

// @f4 0x141de1e30
namespace ns_cleanupLoadedObjecthkbExpressionDataArray {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbExpressionDataArray(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbExpressionDataArray

// @f4 0x141de1e40
namespace ns_getVtablehkbExpressionDataArray {
extern unsigned char hkbExpressionDataArray_vftable[];

void* getVtablehkbExpressionDataArray()
{
    return hkbExpressionDataArray_vftable;
}
}   // namespace ns_getVtablehkbExpressionDataArray

// @f4 0x141de1e50
namespace ns_hkArrayUtil_destruct_hkbExpressionData {
void hkStringPtr_dtor(void* entry);

struct Entry {
    char unk00[0x18];
};

struct Table {
    Entry entries[1];
};

void hkArrayUtil_destruct_hkbExpressionData(Table* table, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        hkStringPtr_dtor(&table->entries[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkbExpressionData

// @f4 0x141de1ed0
namespace ns_hkbExpressionData_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbExpressionData_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkbExpressionData_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de1f00
namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141de1f00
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

struct hkbExpressionData
{
public:
	hkStringPtr m_member;
	char m_tail[16];

	~hkbExpressionData() {}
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

// src: PC_PDB_2019 0x141de1f00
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

template hkArray<hkbExpressionData, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_dtor

// @f4 0x141de1fa0
namespace ns_hkbExpressionDataArray_dtor {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        return *allocator;
    }
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

template <class T, class Allocator>
class hkArray
{
public:
    void clearAndDeallocate()
    {
        for (int i = m_size - 1; i >= 0; --i)
        {
            m_data[i].~T();
        }
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbExpressionData
{
    hkStringPtr m_expression;
    int m_assignmentVariableIndex;
    int m_assignmentEventIndex;
    int8_t m_eventMode;
    bool m_raisedEvent;
    bool m_wasTrueInPreviousFrame;
};

// hkBaseObject vtable.
extern const void* hkBaseObject_vftable[];

// hkbExpressionDataArray: hkReferencedObject header, then the expression array.
struct hkbExpressionDataArray
{
    const void* const* vtable;
    uint32_t m_memSizeAndRefCount;
    hkArray<hkbExpressionData, hkContainerHeapAllocator> m_expressionsData;

    void hkbExpressionDataArray_dtor();
};

// The destructor body: tear down the array, then fall back to the base vtable.
void hkbExpressionDataArray::hkbExpressionDataArray_dtor()
{
    hkbExpressionData* data = m_expressionsData.m_data;
    for (int i = m_expressionsData.m_size - 1; i >= 0; --i)
    {
        data[i].~hkbExpressionData();
    }
    m_expressionsData.m_size = 0;
    if (m_expressionsData.m_capacityAndFlags >= 0)
    {
        hkContainerHeapAllocator::get().bufFree(m_expressionsData.m_data,
                                                (m_expressionsData.m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(hkbExpressionData)));
    }
    m_expressionsData.m_data = 0;
    m_expressionsData.m_capacityAndFlags = 0x80000000;
    const void* const** slot = &vtable;
    *slot = hkBaseObject_vftable;
}
}   // namespace ns_hkbExpressionDataArray_dtor

// @f4 0x141de2070
namespace ns_hkbExpressionData_operator_delete {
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

void hkbExpressionData_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkbExpressionData_operator_delete

// @f4 0x141de20b0
namespace ns_hkbExpressionDataArray_operator_delete {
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

void hkbExpressionDataArray_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbExpressionDataArray_operator_delete

// @f4 0x141de2100
namespace ns_hkbExpressionData_scalar_deleting_dtor {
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
}   // namespace ns_hkbExpressionData_scalar_deleting_dtor

// @f4 0x141de2150
namespace ns_hkbExpressionDataArray_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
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
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkbExpressionDataArray_dtor(hkReferencedObject* self);

void* hkbExpressionDataArray_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbExpressionDataArray_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkbExpressionDataArray_scalar_deleting_dtor

// @f4 0x141de21b0
namespace ns_hkArrayBase_hkbExpressionData_clearAndDeallocate {
// src: PC_PDB_2019 0x141de21b0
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

class hkSignal
{
public:
	void destroy();
};

class hkbExpressionData
{
public:
	hkStringPtr m_name;
	char m_pad[16];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141de21b0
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

template class hkArrayBase<hkbExpressionData>;
}   // namespace ns_hkArrayBase_hkbExpressionData_clearAndDeallocate

// @f4 0x141de2240
namespace ns_hkArrayBase_hkbExpressionData_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141de2240
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbExpressionData
{
    hkStringPtr m_name;
    uint64_t unk08;
    uint64_t unk10;
};


template void hkArrayBase<hkbExpressionData>::clear();
}   // namespace ns_hkArrayBase_hkbExpressionData_clear

// @f4 0x141de2290
namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141de2290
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

class Elem
{
public:
	hkStringPtr m_member;
	char m_tail[16];

	~Elem() {}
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

// src: PC_PDB_2019 0x141de2290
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

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbExpressionData_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142afb690
namespace ns_init_hkbEvaluateExpressionModifierClass {
extern unsigned char hkbEvaluateExpressionModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbEvaluateExpressionModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbEvaluateExpressionModifierClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierClass, "hkbEvaluateExpressionModifier", hkbModifierClass, 120, 0, 0, 0, 0, hkbEvaluateExpressionModifier_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbEvaluateExpressionModifierClass

// @f4 0x142afb700
namespace ns_init_hkbEvaluateExpressionModifierInternalExpressionDataClass {
extern unsigned char hkbEvaluateExpressionModifier_InternalExpressionDataClass_Members[];
extern unsigned char hkbEvaluateExpressionModifierInternalExpressionDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEvaluateExpressionModifierInternalExpressionDataClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierInternalExpressionDataClass, "hkbEvaluateExpressionModifierInternalExpressionData", 0, 2, 0, 0, 0, 0, hkbEvaluateExpressionModifier_InternalExpressionDataClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEvaluateExpressionModifierInternalExpressionDataClass

// @f4 0x142afb760
namespace ns_init_hkbEvaluateExpressionModifierTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbEvaluateExpressionModifierTypeInfo;
void finishLoadedObjecthkbEvaluateExpressionModifier(void* object, int finishing);
void cleanupLoadedObjecthkbEvaluateExpressionModifier(void* object);
const void* getVtablehkbEvaluateExpressionModifier();

void init_hkbEvaluateExpressionModifierTypeInfo()
{
    const void* modifierVtable = getVtablehkbEvaluateExpressionModifier();
    hkbEvaluateExpressionModifierTypeInfo.name = "hkbEvaluateExpressionModifier";
    hkbEvaluateExpressionModifierTypeInfo.scopedName = "!hkbEvaluateExpressionModifier";
    hkbEvaluateExpressionModifierTypeInfo.finish = finishLoadedObjecthkbEvaluateExpressionModifier;
    hkbEvaluateExpressionModifierTypeInfo.cleanup = cleanupLoadedObjecthkbEvaluateExpressionModifier;
    hkbEvaluateExpressionModifierTypeInfo.vtable = modifierVtable;
    hkbEvaluateExpressionModifierTypeInfo.objectSize = 0x78;
}
}   // namespace ns_init_hkbEvaluateExpressionModifierTypeInfo

// @f4 0x142afb7c0
namespace ns_init_hkbExpressionDataArrayClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbExpressionDataArrayClass;
extern const hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkbExpressionDataArrayClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hkbExpressionDataArrayClass()
{
    hkClass_ctor(&hkbExpressionDataArrayClass, "hkbExpressionDataArray",
        &hkReferencedObjectClass_2, 0x20, 0, 0, 0, 0, &hkbExpressionDataArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbExpressionDataArrayClass

// @f4 0x142afb830
namespace ns_init_hkbExpressionDataArrayTypeInfo {
extern const char* hkbExpressionDataArrayTypeInfo;
extern const char* hkbExpressionDataArrayTypeInfo_m_scopedName;
extern void* hkbExpressionDataArrayTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExpressionDataArrayTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExpressionDataArrayTypeInfo_m_vtable;
extern unsigned __int64 hkbExpressionDataArrayTypeInfo_m_size;
void* getVtablehkbExpressionDataArray();
void finishLoadedObjecthkbExpressionDataArray(void* apObject);
void cleanupLoadedObjecthkbExpressionDataArray(void* apObject);

void init_hkbExpressionDataArrayTypeInfo()
{
	void* pType = getVtablehkbExpressionDataArray();
	hkbExpressionDataArrayTypeInfo = "hkbExpressionDataArray";
	hkbExpressionDataArrayTypeInfo_m_scopedName = "!hkbExpressionDataArray";
	hkbExpressionDataArrayTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExpressionDataArray;
	hkbExpressionDataArrayTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExpressionDataArray;
	hkbExpressionDataArrayTypeInfo_m_vtable = pType;
	hkbExpressionDataArrayTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbExpressionDataArrayTypeInfo

// @f4 0x142afb890
namespace ns_init_hkbExpressionDataClass {
extern const char hkbExpressionDataEnums[];
extern unsigned char hkbExpressionData_Default[];
extern unsigned char hkbExpressionDataClass_Members[];
extern unsigned char hkbExpressionDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, const char*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbExpressionDataClass()
{
    hkClass_ctor(hkbExpressionDataClass, "hkbExpressionData", 0, 24, 0, 0, hkbExpressionDataEnums, 1, hkbExpressionDataClass_Members, 6, hkbExpressionData_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbExpressionDataClass

// @f4 0x142afb900
namespace ns_init_hkbExpressionDataClass_Members {
extern uint64_t hkbExpressionDataExpressionEventModeEnum;
extern uint64_t hkbExpressionDataClass_Members_3_m_enum;

void init_hkbExpressionDataClass_Members()
{
    hkbExpressionDataClass_Members_3_m_enum = hkbExpressionDataExpressionEventModeEnum;
}
}   // namespace ns_init_hkbExpressionDataClass_Members
