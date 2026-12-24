// Functions of Havok/common/serialize/data/util/hkDataWorldCloner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>
#include "havok_base.h"
#include <cstdint>

// @f4 0x14193cd40
namespace ns_hkDataWorldCloner_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    unsigned int m1c; // +0x1c
};


Object* hkDataWorldCloner_ctor(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m1c = 0xffffffff;
    return apArg1;
}
}   // namespace ns_hkDataWorldCloner_ctor

// @f4 0x14193cd70
namespace ns_hkDataWorldCloner_clone {
struct hkDataWorld;
struct hkDataObject;

struct hkResult
{
    int m_enum;
};

struct hkRefCounted
{
    void* vtable;
    uint16_t refCount16;
    uint16_t pad0a;
    int refCount32;
};

struct hkDataWorldVtable
{
    void* pad00[8];
    hkDataObject* (*getRoot)(void* world, hkRefCounted** out);
};

struct LocalHkDataWorld
{
    hkDataWorldVtable* vtable;
};

class hkDataWorldCloner
{
public:
    hkResult clone();

private:
    void* m_dstWorld;
    const LocalHkDataWorld* m_srcWorld;
    uint8_t m_copied[16];
};

extern "C" void hkDataWorldCloner_copyObject(hkDataWorldCloner* cloner, hkRefCounted** out, hkDataObject* source);

static inline void hkDataWorldCloner_decRef(hkRefCounted* ref, int delta)
{
    if (ref != nullptr)
    {
        ref->refCount16 = (uint16_t)(ref->refCount16 + (uint16_t)delta);
        if (--ref->refCount32 == 0)
        {
            void** vtable = (void**)ref->vtable;
            ((void (*)(hkRefCounted*, int))vtable[0])(ref, 1);
        }
    }
}

// src: PC_PDB_2019 0x14193cd70
hkResult hkDataWorldCloner::clone()
{
    hkRefCounted* sourceRef;
    hkDataObject* source = m_srcWorld->vtable->getRoot((void*)m_srcWorld, &sourceRef);

    hkRefCounted* copiedRef;
    hkDataWorldCloner_copyObject(this, &copiedRef, source);

    hkDataWorldCloner_decRef(copiedRef, -1);
    hkDataWorldCloner_decRef(sourceRef, -1);

    hkResult result;
    result.m_enum = 0;
    return result;
}
}   // namespace ns_hkDataWorldCloner_clone

// @f4 0x14193db40
namespace ns_hkDataWorldCloner_getClassMemberInfos {
struct hkDataClass_MemberInfo
{
    uint64_t m_unk00;
    uint64_t m_unk08;
    void* m_type;
    uint64_t m_unk18;
};

struct hkTypeManager_Type;
struct hkDataClassImpl;

struct hkArrayView
{
    hkDataClass_MemberInfo* data;
    int size;
    int capacity;
};

struct hkDataClass
{
    hkDataClassImpl* m_impl;
};

struct hkDataWorldCloner
{
    void* m_dstWorld;
    void* m_srcWorld;
    uint64_t m_copied[2];

    // src: PC_PDB_2019 0x14193db40
    void getClassMemberInfos(hkArrayView& dstInfos, hkDataClass const& dstClass, hkDataClass const& srcClass);
};

extern "C" hkTypeManager_Type* hkTypeManager_Type_findTerminal(hkTypeManager_Type* type);
extern "C" const char* hkTypeManager_Type_getTypeName(hkTypeManager_Type* type);
extern "C" hkDataClassImpl* hkDataWorldCloner_findDestClass(hkDataWorldCloner* self, const char* name);
hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int count, int itemSize);
extern "C" hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

static __forceinline int getClassCount(hkDataClass const& cls)
{
    void** vtable = *(void***)cls.m_impl;
    return ((int (__fastcall *)(hkDataClassImpl*))vtable[9])(cls.m_impl);
}

static __forceinline void fillMemberInfos(hkDataClass const& cls, hkArrayView& infos)
{
    void** vtable = *(void***)cls.m_impl;
    ((void (__fastcall *)(hkDataClassImpl*, void*))vtable[12])(cls.m_impl, &infos);
}

static __forceinline void setSizeAndClear(hkArrayView& arr, int newSize)
{
    int oldSize = arr.size;
    int extra = newSize - oldSize;
    hkDataClass_MemberInfo* items = arr.data + oldSize;
    for (int i = 0; i < extra; ++i)
    {
        hkDataClass_MemberInfo* item = items + i;
        if (item)
        {
            item->m_unk00 = 0;
            item->m_unk08 = 0;
            item->m_type = 0;
            item->m_unk18 = 0;
        }
    }
    arr.size = newSize;
}

static __forceinline void reserveIfNeeded(hkArrayView& arr, int count)
{
    const int capacity = arr.capacity & 0x3fffffff;
    if (capacity < count) {
        int cap2 = 2 * capacity;
        int newSize = (count < cap2) ? cap2 : count;
        hkArrayUtil_reserve(hkContainerTempAllocator_s_alloc, &arr, newSize, 0x20);
    }
}

// src: PC_PDB_2019 0x14193db40
void hkDataWorldCloner::getClassMemberInfos(hkArrayView& dstInfos, hkDataClass const& dstClass, hkDataClass const& srcClass)
{
    int dstCount = getClassCount(dstClass);
    reserveIfNeeded(dstInfos, dstCount);
    setSizeAndClear(dstInfos, dstCount);
    fillMemberInfos(dstClass, dstInfos);

    hkArrayView srcInfos;
    srcInfos.data = 0;
    srcInfos.size = 0;
    srcInfos.capacity = (int)0x80000000;
    int srcCount = getClassCount(srcClass);
    reserveIfNeeded(srcInfos, srcCount);
    setSizeAndClear(srcInfos, srcCount);
    fillMemberInfos(srcClass, srcInfos);

    int i = 0;
    int n = getClassCount(srcClass);
    for (; i < n; ++i) {
        hkDataClass_MemberInfo* info = srcInfos.data + i;
        hkTypeManager_Type* terminal = hkTypeManager_Type_findTerminal((hkTypeManager_Type*)info->m_type);
        if (*(int*)terminal == 6)
            hkDataWorldCloner_findDestClass(this, hkTypeManager_Type_getTypeName(terminal));
        n = getClassCount(srcClass);
    }

    srcInfos.size = 0;
    if (srcInfos.capacity >= 0) {
        hkMemoryAllocator& alloc = hkContainerTempAllocator_s_alloc;
        alloc.bufFree(srcInfos.data, (srcInfos.capacity & 0x3fffffff) * 32);
    }
}
}   // namespace ns_hkDataWorldCloner_getClassMemberInfos

// @f4 0x14193e1f0
namespace ns_hkDataWorldCloner_copySimpleValue_hkDataObject_Value {
struct Node;

struct Cloner {
    void* m_dstWorld;
    void* m_srcWorld;
    uint8_t m_copied[16];
};

struct RefObject;

struct Vtable {
    void (*Release)(RefObject*, int);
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
    void* (*unk58)(RefObject*, void*);
    int (*unk60)(RefObject*, void*);
    RefObject* (*unk68)(RefObject*, void*);
    void* (*unk70)(RefObject*, void*, int);
    float (*unk78)(RefObject*, void*);
    void* unk80;
    void (*unk88)(RefObject*, void*, int);
    void (*unk90)(RefObject*, void*, void*, int);
    void* unk98;
    void (*unka0)(RefObject*, void*, float);
    void (*unka8)(RefObject*, void*, void*);
    void* unkb0;
    void (*unkb8)(RefObject*, void*, RefObject*);
};

struct RefObject {
    Vtable* vtable;
    uint16_t count;
    uint8_t unk0a[2];
    uint32_t refCount;
};

struct DataHandle {
    RefObject* unk00;
    void* unk08;
};

struct TypeInfo {
    uint32_t value;
};

struct Type {
    int32_t code;
    uint8_t unk04[4];
    TypeInfo* unk08;
};

struct Context;

uint64_t hkDataObject_Value_getType(Context* src);
int hkTypeManager_Type_getTupleSize(Node*);
DataHandle* hkDataWorldCloner_copyObject(Cloner* cloner, DataHandle* result,
                                    RefObject** object);

static inline void AddRef(RefObject* object) {
    ++object->count;
    ++object->refCount;
}

static inline void ReleaseRef(RefObject* object) {
    if (!object)
        return;
    object->count += static_cast<uint16_t>(-1);
    if (--object->refCount == 0)
        object->vtable->Release(object, 1);
}

// src: PC_PDB_2019 0x14193e1f0
void hkDataWorldCloner_copySimpleValue_hkDataObject_Value(Cloner* cloner, DataHandle* dst, DataHandle* src)
{
    Type* type = (Type*)hkDataObject_Value_getType((Context*)src);
    switch (type->code) {
    case 2:
    case 4: {
        int value = src->unk00->vtable->unk60(src->unk00, src->unk08);
        dst->unk00->vtable->unk88(dst->unk00, dst->unk08, value);
        break;
    }
    case 3: {
        float value = src->unk00->vtable->unk78(src->unk00, src->unk08);
        dst->unk00->vtable->unka0(dst->unk00, dst->unk08, value);
        break;
    }
    case 9: {
        if (type->unk08->value == 3) {
            uint32_t kind = hkTypeManager_Type_getTupleSize((Node*)type);
            void* member = src->unk00->vtable->unk70(src->unk00, src->unk08, static_cast<int>(kind));
            uint32_t kind2 = hkTypeManager_Type_getTupleSize((Node*)type);
            dst->unk00->vtable->unk90(dst->unk00, dst->unk08, member, static_cast<int>(kind2));
        }
        break;
    }
    case 6:
    case 7: {
        RefObject* held = src->unk00->vtable->unk68(src->unk00, src->unk08);
        if (held)
            AddRef(held);
        DataHandle result;
        DataHandle* copied = hkDataWorldCloner_copyObject(cloner, &result, &held);
        dst->unk00->vtable->unkb8(dst->unk00, dst->unk08, copied->unk00);
        ReleaseRef(result.unk00);
        ReleaseRef(held);
        break;
    }
    case 5: {
        void* pointer = src->unk00->vtable->unk58(src->unk00, src->unk08);
        dst->unk00->vtable->unka8(dst->unk00, dst->unk08, pointer);
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_hkDataWorldCloner_copySimpleValue_hkDataObject_Value

// @f4 0x14193e3c0
namespace ns_hkArrayUtil_destruct_hkDataClass_Cinfo {
// src: PC_PDB_2019 0x14193e3c0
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

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkMemoryAllocator2
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct Elem24
{
	char m_pad[24];
};

class Arr
{
public:
	Elem24* m_data;
	int m_size;
	int m_capacityAndFlags;

	~Arr()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Elem24));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Elem
{
	char m_pad[0x18];
	Arr m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkDataClass_Cinfo

// @f4 0x14193e480
namespace ns_hkMap_ctor_hkDataWorldCloner {
void hkMapBase_ctor_hkDataWorldCloner(void*);

void* hkMap_ctor_hkDataWorldCloner(void* apArg1)
{
    hkMapBase_ctor_hkDataWorldCloner(apArg1);
    return apArg1;
}
}   // namespace ns_hkMap_ctor_hkDataWorldCloner

// @f4 0x14193e4c0
namespace ns_hkMapBase_ctor_hkDataWorldCloner {
void hkMapBase_init_hkDataWorldCloner(void*);

void* hkMapBase_ctor_hkDataWorldCloner(void* apArg1)
{
    hkMapBase_init_hkDataWorldCloner(apArg1);
    return apArg1;
}
}   // namespace ns_hkMapBase_ctor_hkDataWorldCloner

// @f4 0x14193e4e0
namespace ns_hkArray_hkDataClass_Cinfo_hkContainerTempAllocator_dtor {
// src: PC_PDB_2019 0x14193e4e0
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

struct Inner
{
	char m_pad[24];
};

class hkArrayInHeap
{
public:
	Inner* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayInHeap()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(Inner));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkDataClass
{
	struct Cinfo
	{
		char m_pad0[0x18];
		hkArrayInHeap m_items;
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x14193e4e0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		A& alloc = (A&)hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkDataClass::Cinfo, hkContainerTempAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hkDataClass_Cinfo_hkContainerTempAllocator_dtor

// @f4 0x14193e5b0
namespace ns_hkMap_operator_new_int_hkMapOperations {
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

void* hkMap_operator_new_int_hkMapOperations()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMap_operator_new_int_hkMapOperations

// @f4 0x14193e5f0
namespace ns_hkMapBase_operator_new_int {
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

void* hkMapBase_operator_new_int()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMapBase_operator_new_int

// @f4 0x14193e640
namespace ns_hkMap_operator_delete_int_hkMapOperations {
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

void hkMap_operator_delete_int_hkMapOperations(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMap_operator_delete_int_hkMapOperations

// @f4 0x14193e690
namespace ns_hkMapBase_operator_delete_int {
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

void hkMapBase_operator_delete_int(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMapBase_operator_delete_int

// @f4 0x14193e6d0
namespace ns_hkDataClass_Cinfo_operator_delete {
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

void hkDataClass_Cinfo_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hkDataClass_Cinfo_operator_delete

// @f4 0x14193e740
namespace ns_hkDataClass_Cinfo_scalar_deleting_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* data;
    uint32_t field20;
    int32_t count;
};

struct TlsWorker {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* buffer, uint32_t size);
};

struct TlsBlock {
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
    TlsWorker* worker;
};

Object* hkDataClass_Cinfo_scalar_deleting_dtor(Object* object, int flag)
{
    int32_t count = object->count;
    object->field20 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 24;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(object->data, bytes);
    }
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    if (flag & 1)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->worker->unk10(object, 40);
    }
    return object;
}
}   // namespace ns_hkDataClass_Cinfo_scalar_deleting_dtor

// @f4 0x14193e810
namespace ns_hkArrayBase_hkDataClass_Cinfo_clearAndDeallocate {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x14193e810
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkTypeManager
{
public:
    struct Type;
};

class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            const char*          name;
            hkTypeManager::Type* type;
            const void*          valuePtr;
        };

        const char*                               name;
        int                                       version;
        const char*                               parent;
        hkArray<Member, hkContainerHeapAllocator> members;
    };
};

template void hkArrayBase<hkDataClass::Cinfo>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_clearAndDeallocate

// @f4 0x14193e8e0
namespace ns_hkArrayBase_hkDataClass_Cinfo_expandOne {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // src: PC_PDB_2019 0x14193e8e0
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

class hkTypeManager
{
public:
    struct Type;
};

class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            const char*          name;
            hkTypeManager::Type* type;
            const void*          valuePtr;
        };

        const char*                               name;
        int                                       version;
        const char*                               parent;
        hkArray<Member, hkContainerHeapAllocator> members;
    };
};

template hkDataClass::Cinfo& hkArrayBase<hkDataClass::Cinfo>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_expandOne

// @f4 0x14193e950
namespace ns_hkArrayBase_hkDataClass_Cinfo_reserve {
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

HashSlot* hkArrayBase_hkDataClass_Cinfo_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x28);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_reserve

// @f4 0x14193e9a0
namespace ns_hkArrayBase_hkDataClass_Cinfo_clear {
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
    void clear();
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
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
    void clearAndDeallocate();
    __forceinline ~hkArray() {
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
class hkDataClass {
public:
    struct Cinfo {
        struct Member { const char* name; int type; int tuple; const char* typeName; };
        const char* name;    // 00
        int version;         // 08
        const char* parent;  // 10
        hkArray<Member, hkContainerHeapAllocator> members;   // 18
    };
};

// src: PC_PDB_2019 0x14193e9a0
template <>
void hkArrayBase<hkDataClass::Cinfo>::clear() {
    destruct(m_data, m_size);
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_clear

// @f4 0x14193ea30
namespace ns_hkArray_hkDataClass_Cinfo_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x14193ea30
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

struct InnerB
{
	char m_pad[24];
};

class hkArrayInHeapB
{
public:
	InnerB* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayInHeapB()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(InnerB));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkDataClass
{
	struct CinfoB
	{
		char m_pad0[0x18];
		hkArrayInHeapB m_items;
	};
}

template <typename T, typename A>
class hkArrayOutB
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOutB();
};

// src: PC_PDB_2019 0x14193ea30
template <typename T, typename A>
hkArrayOutB<T, A>::~hkArrayOutB()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		A& alloc = (A&)hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOutB<hkDataClass::CinfoB, hkContainerTempAllocator>::~hkArrayOutB();
}   // namespace ns_hkArray_hkDataClass_Cinfo_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x14193eaf0
namespace ns_hkArray_hkDataClass_Cinfo_hkContainerTempAllocator_expandOne {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14193eaf0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }

    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

class hkTypeManager
{
public:
    struct Type;
};

class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            const char*          name;
            hkTypeManager::Type* type;
            const void*          valuePtr;
        };

        const char*                               name;
        int                                       version;
        const char*                               parent;
        hkArray<Member, hkContainerHeapAllocator> members;
    };
};

template hkDataClass::Cinfo& hkArray<hkDataClass::Cinfo, hkContainerTempAllocator>::expandOne();
}   // namespace ns_hkArray_hkDataClass_Cinfo_hkContainerTempAllocator_expandOne

// @f4 0x14193eb60
namespace ns_hkMap_findOrInsertKey_int_hkMapOperations {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};


template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    typedef hkMapBase<KEY, VAL, OPS> ParentType;
    typedef typename ParentType::Iterator Iterator;

    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x14193eb60
    Iterator findOrInsertKey(KEY key, VAL def)
    {
        return ParentType::findOrInsertKey(Allocator::get(this), key, def);
    }
};

template Dummy* hkMap<hkDataObject_Handle, int>::findOrInsertKey(hkDataObject_Handle key, int def);
}   // namespace ns_hkMap_findOrInsertKey_int_hkMapOperations

// @f4 0x14193eb90
namespace ns_hkMapBase_findOrInsertKey_int {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x14193eb90
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template Dummy* hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(hkMemoryAllocator& alloc, hkDataObject_Handle key, int def);
}   // namespace ns_hkMapBase_findOrInsertKey_int

// @f4 0x14193ec50
namespace ns_hkMapBase_get_int {
class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkDataObject_Handle
{
    void* p0;   // 0x00
    void* p1;   // 0x08
};

template <class K>
struct hkMapOperations
{
};

template <class KEY, class VAL, class OPS>
class hkMapBase
{
public:
    // Opaque iterator: the index of a pair, past m_hashMod when not found.
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;   // 0x00
        VAL val;   // 0x10
    };

    Iterator findKey(KEY key) const;
    hkResult get(KEY key, VAL* out) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<intptr_t>(it)) <= m_hashMod; }
    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<intptr_t>(it))].val; }

    Pair* m_elem;     // 0x00
    int m_numElems;   // 0x08
    int m_hashMod;    // 0x0C
};

// Looks the key up and copies its value out when present.
// src: PC_PDB_2019 0x14193ec50
template <>
hkResult hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::get(hkDataObject_Handle key, int* out) const
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        *out = getValue(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}
}   // namespace ns_hkMapBase_get_int

// @f4 0x14193edf0
namespace ns_hkMapBase_hasKey_int {
class Dummy;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template <typename K> struct hkMapOperations {};

class hkBool
{
public:
    hkBool(bool b) : m_bool(b ? 1 : 0) {}
    char m_bool;
};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair { K key; V value; };
    Dummy* findKey(hkDataObject_Handle key) const;
    hkBool hasKey(hkDataObject_Handle key) const;

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x14193edf0
template <>
hkBool hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::hasKey(hkDataObject_Handle key) const
{
    return (int)(intptr_t)findKey(key) <= m_hashMod;
}
}   // namespace ns_hkMapBase_hasKey_int

// @f4 0x14193ee30
namespace ns_hkMapBase_init_hkDataWorldCloner {
// src: PDB 1.10.155 hkMapBase<hkDataObject_Handle,int,hkMapOperations<hkDataObject_Handle> >::init


struct hkMapPair
{
    uintptr_t key;
    int value;
    uint8_t unknown_0C[12];
};

struct hkMapBase
{
    hkMapPair* pairs;
    int sentinel;
    int maxPairs;

    void init(hkMapPair* data, unsigned int numBytes);
};

void hkMapBase::init(hkMapPair* data, unsigned int numBytes)
{
    int count = static_cast<int>(numBytes / sizeof(hkMapPair));

    sentinel = 0x80000000;
    pairs = data;
    maxPairs = count - 1;

    for (int i = 0; i < count; ++i)
        pairs[i].key = static_cast<uintptr_t>(-1);
}
}   // namespace ns_hkMapBase_init_hkDataWorldCloner

// @f4 0x14193ee90
namespace ns_hkMapBase_isOk_int {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Checks that every entry can be reached from its hash.
    // src: PC_PDB_2019 0x14193ee90
    hkBool isOk() const
    {
        for (int i = 0; i <= m_hashMod; ++i)
        {
            if (OPS::isValid(m_elem[i].key))
            {
                hkUint32 j = OPS::hash(m_elem[i].key, m_hashMod);
                while (!OPS::equal(m_elem[j].key, m_elem[i].key))
                {
                    j = (j + 1) & m_hashMod;
                }
            }
        }
        return true;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkBool hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::isOk() const;
}   // namespace ns_hkMapBase_isOk_int

// @f4 0x14193ef20
namespace ns_hkMapBase_remove_hkDataObject_Handle_int_hkMapOperations {
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
class Dummy;
struct hkDataObject_Handle { void* p0; void* p1; };
template <class K> struct hkMapOperations {};
template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    typedef Dummy* Iterator;
    Iterator findKey(KEY key) const;
    void remove(Iterator it);
    hkResult remove(KEY key);
    bool isValid(Iterator it) const { return int(uintptr_t(it)) <= m_hashMod; }
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x14193ef20
template <>
hkResult hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::remove(hkDataObject_Handle key) {
    Iterator it = findKey(key);
    if (isValid(it)) {
        remove(it);
        return hkResult(0);
    }
    return hkResult(1);
}
}   // namespace ns_hkMapBase_remove_hkDataObject_Handle_int_hkMapOperations

// @f4 0x14193ef80
namespace ns_hkArray_hkDataClass_Cinfo_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[40];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14193ef80
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkDataClass_Cinfo_hkContainerTempAllocator_reserve

// @f4 0x14193f040
namespace ns_hkMap_tryInsert_int_hkMapOperations {
// src: PC_PDB_2019 0x14193f040

class hkMemoryAllocator;

extern "C" {
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
}

struct hkResult {
    int m_enum;
};

struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

template <class K>
struct hkMapOperations {
};

struct hkContainerHeapAllocator {
};

template <class K, class V, class OPS>
class hkMapBase {
public:
    unsigned int tryInsert(hkMemoryAllocator& allocator, K key, V value, hkResult& result);
};

template <class K, class V, class OPS, class ALLOC>
class hkMap : public hkMapBase<K, V, OPS> {
public:
    unsigned int tryInsert(K key, V value, hkResult& result);
};

unsigned int hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::tryInsert(
    hkDataObject_Handle key, int value, hkResult& result)
{
    hkDataObject_Handle copy = key;
    return hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::tryInsert(
        hkContainerHeapAllocator_s_alloc, copy, value, result);
}
}   // namespace ns_hkMap_tryInsert_int_hkMapOperations

// @f4 0x14193f070
namespace ns_hkMapBase_tryInsert_int {
typedef unsigned int hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    enum
    {
        NUM_ELEMS_MASK = 0x7fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Inserts key/val, first growing the table when it is more than half full; res reports the growth.
    // src: PC_PDB_2019 0x14193f070
    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res)
    {
        if ((m_numElems & static_cast<int>(NUM_ELEMS_MASK)) * 2 > m_hashMod)
        {
            res = resizeTable(alloc, m_hashMod + m_hashMod + 2);
            if (res.m_enum != HK_SUCCESS)
            {
                return 0;
            }
        }
        else
        {
            res = HK_SUCCESS;
        }
        return insert(alloc, key, val);
    }

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template hkBool32 hkMapBase<hkDataObject_Handle, int>::tryInsert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val, hkResult& res);
}   // namespace ns_hkMapBase_tryInsert_int
