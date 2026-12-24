// Functions of Havok/animation/animation/classes/reflections/hkaFootstepAnalysisInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12b70
namespace ns_finishLoadedObjecthkaFootstepAnalysisInfo {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkaFootstepAnalysisInfo_ctor(void* apThis);

void finishLoadedObjecthkaFootstepAnalysisInfo(void* apThis)
{
	if (apThis)
		hkaFootstepAnalysisInfo_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkaFootstepAnalysisInfo

// @f4 0x141e12b90
namespace ns_cleanupLoadedObjecthkaFootstepAnalysisInfo {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaFootstepAnalysisInfo(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaFootstepAnalysisInfo

// @f4 0x141e12ba0
namespace ns_getVtablehkaFootstepAnalysisInfo {
// src: PC_PDB_2019 0x141e12ba0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkaFootstepAnalysisInfo
{
public:
    hkaFootstepAnalysisInfo(hkFinishLoadedObjectFlag flag);

private:
    uint8_t m_body[0xc8];
};

const void* getVtablehkaFootstepAnalysisInfo()
{
    hkaFootstepAnalysisInfo u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkaFootstepAnalysisInfo

// @f4 0x141e12bd0
namespace ns_finishLoadedObjecthkaFootstepAnalysisInfoContainer {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkaFootstepAnalysisInfoContainer_vftable;

void finishLoadedObjecthkaFootstepAnalysisInfoContainer(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkaFootstepAnalysisInfoContainer_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkaFootstepAnalysisInfoContainer

// @f4 0x141e12bf0
namespace ns_cleanupLoadedObjecthkaFootstepAnalysisInfoContainer {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaFootstepAnalysisInfoContainer(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaFootstepAnalysisInfoContainer

// @f4 0x141e12c00
namespace ns_getVtablehkaFootstepAnalysisInfoContainer {
extern unsigned char hkaFootstepAnalysisInfoContainer_vftable[];

void* getVtablehkaFootstepAnalysisInfoContainer()
{
    return hkaFootstepAnalysisInfoContainer_vftable;
}
}   // namespace ns_getVtablehkaFootstepAnalysisInfoContainer

// @f4 0x141e12c10
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkaFootstepAnalysisInfo {
// hkArrayUtil_destruct_hkRefPtr_hkaFootstepAnalysisInfo: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkaFootstepAnalysisInfo(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkaFootstepAnalysisInfo<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkaFootstepAnalysisInfo

// @f4 0x141e12cc0
namespace ns_hkArray_hkRefPtr_hkaFootstepAnalysisInfo_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkaFootstepAnalysisInfo : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141e12cc0
template <>
hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkaFootstepAnalysisInfo_hkContainerHeapAllocator_dtor

// @f4 0x141e12da0
namespace ns_hkRefPtr_hkaFootstepAnalysisInfo_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkaFootstepAnalysisInfo_dtor

// @f4 0x141e12e30
namespace ns_hkaFootstepAnalysisInfoContainer_operator_delete {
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

void hkaFootstepAnalysisInfoContainer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaFootstepAnalysisInfoContainer_operator_delete

// @f4 0x141e12e80
namespace ns_hkRefPtr_hkaFootstepAnalysisInfo_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141e12e80

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkaFootstepAnalysisInfo_scalar_deleting_dtor

// @f4 0x141e12ef0
namespace ns_hkaFootstepAnalysisInfoContainer_scalar_deleting_dtor {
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

extern void hkaFootstepAnalysisInfoContainer_dtor(hkReferencedObject* self);

void* hkaFootstepAnalysisInfoContainer_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkaFootstepAnalysisInfoContainer_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkaFootstepAnalysisInfoContainer_scalar_deleting_dtor

// @f4 0x141e12f50
namespace ns_hkArrayBase_hkRefPtr_hkaFootstepAnalysisInfo_clearAndDeallocate {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkMemoryAllocator {
    virtual void f00() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void f18() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141e12f50
void hkArrayBase::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hkRefPtr));
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkaFootstepAnalysisInfo_clearAndDeallocate

// @f4 0x141e13020
namespace ns_hkArrayBase_hkRefPtr_hkaFootstepAnalysisInfo_clear {
struct hkReferencedObject {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr {
    const hkReferencedObject* m_pntr;
    ~hkRefPtr() {
        const hkReferencedObject* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase {
    hkRefPtr* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141e13020
void hkArrayBase::clear() {
    hkRefPtr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkaFootstepAnalysisInfo_clear

// @f4 0x141e130d0
namespace ns_hkArray_clearAndDeallocate_hkaFootstepAnalysisInfo {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void clearAndDeallocate();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, (this->m_capacityAndFlags & hkArrayBase<T>::CAPACITY_MASK) * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkaFootstepAnalysisInfo : public hkReferencedObject {};

// src: PC_PDB_2019 0x141e130d0
template <>
void hkArray<hkRefPtr<hkaFootstepAnalysisInfo>, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(m_data, m_size);
    m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_hkaFootstepAnalysisInfo

// @f4 0x142b13f80
namespace ns_init_hkaFootstepAnalysisInfoClass {
extern unsigned char hkaFootstepAnalysisInfoClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaFootstepAnalysisInfoClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaFootstepAnalysisInfoClass()
{
    hkClass_ctor(hkaFootstepAnalysisInfoClass, "hkaFootstepAnalysisInfo", hkReferencedObjectClass_2, 208, 0, 0, 0, 0, hkaFootstepAnalysisInfoClass_Members, 14, 0, 0, 0, 1);
}
}   // namespace ns_init_hkaFootstepAnalysisInfoClass

// @f4 0x142b13ff0
namespace ns_init_hkaFootstepAnalysisInfoContainerClass {
extern unsigned char hkaFootstepAnalysisInfoContainerClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaFootstepAnalysisInfoContainerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaFootstepAnalysisInfoContainerClass()
{
    hkClass_ctor(hkaFootstepAnalysisInfoContainerClass, "hkaFootstepAnalysisInfoContainer", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkaFootstepAnalysisInfoContainerClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkaFootstepAnalysisInfoContainerClass

// @f4 0x142b14060
namespace ns_init_hkaFootstepAnalysisInfoContainerTypeInfo {
extern const char* hkaFootstepAnalysisInfoContainerTypeInfo;
extern const char* hkaFootstepAnalysisInfoContainerTypeInfo_m_scopedName;
extern void* hkaFootstepAnalysisInfoContainerTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaFootstepAnalysisInfoContainerTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaFootstepAnalysisInfoContainerTypeInfo_m_vtable;
extern unsigned __int64 hkaFootstepAnalysisInfoContainerTypeInfo_m_size;
void* getVtablehkaFootstepAnalysisInfoContainer();
void finishLoadedObjecthkaFootstepAnalysisInfoContainer(void* apObject);
void cleanupLoadedObjecthkaFootstepAnalysisInfoContainer(void* apObject);

void init_hkaFootstepAnalysisInfoContainerTypeInfo()
{
	void* pType = getVtablehkaFootstepAnalysisInfoContainer();
	hkaFootstepAnalysisInfoContainerTypeInfo = "hkaFootstepAnalysisInfoContainer";
	hkaFootstepAnalysisInfoContainerTypeInfo_m_scopedName = "!hkaFootstepAnalysisInfoContainer";
	hkaFootstepAnalysisInfoContainerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaFootstepAnalysisInfoContainer;
	hkaFootstepAnalysisInfoContainerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaFootstepAnalysisInfoContainer;
	hkaFootstepAnalysisInfoContainerTypeInfo_m_vtable = pType;
	hkaFootstepAnalysisInfoContainerTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkaFootstepAnalysisInfoContainerTypeInfo

// @f4 0x142b140c0
namespace ns_init_hkaFootstepAnalysisInfoTypeInfo {
extern const void* hkaFootstepAnalysisInfoTypeInfo;
extern const void* hkaFootstepAnalysisInfoTypeInfo_m_scopedName;
extern void (*hkaFootstepAnalysisInfoTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkaFootstepAnalysisInfoTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkaFootstepAnalysisInfoTypeInfo_m_vtable;
extern unsigned __int64 hkaFootstepAnalysisInfoTypeInfo_m_size;
extern char str_hkaFootstepAnalysisInfo[];
extern char str_hkaFootstepAnalysisInfo_2[];
void* getVtablehkaFootstepAnalysisInfo();
void finishLoadedObjecthkaFootstepAnalysisInfo();
void cleanupLoadedObjecthkaFootstepAnalysisInfo();

void init_hkaFootstepAnalysisInfoTypeInfo()
{
	void* pResult = getVtablehkaFootstepAnalysisInfo();
	hkaFootstepAnalysisInfoTypeInfo = str_hkaFootstepAnalysisInfo;
	hkaFootstepAnalysisInfoTypeInfo_m_scopedName = str_hkaFootstepAnalysisInfo_2;
	hkaFootstepAnalysisInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaFootstepAnalysisInfo;
	hkaFootstepAnalysisInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaFootstepAnalysisInfo;
	hkaFootstepAnalysisInfoTypeInfo_m_vtable = pResult;
	hkaFootstepAnalysisInfoTypeInfo_m_size = 0xd0;
}
}   // namespace ns_init_hkaFootstepAnalysisInfoTypeInfo
