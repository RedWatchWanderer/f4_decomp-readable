// Functions of bsanimation/BSBehaviorGraphSwapSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1416f9040
namespace ns_hkbSymbolIdMap_dtor {
class MemoryAllocator {
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int n);
    virtual void BlockFree(void* p, int n);
    virtual void* BufAlloc(int& n);
    virtual void BufFree(void* p, int n);
};
extern char hkContainerHeapAllocator_s_alloc[];

template <class T>
struct HkArray {
    T* data;
    int32_t size;
    int32_t capacityAndFlags;
    ~HkArray()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            ((MemoryAllocator*)hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

struct SubObject {
    uint8_t bytes[0x10];
};
extern void hkMapBase_clearAndDeallocate_hkMap(SubObject* s, void* allocator);
extern void hkMapBase_dtor_hkMap(SubObject* s);

class Holder : public hkBaseObject {
public:
    uint64_t unk08;
    HkArray<uint32_t> values;     // +0x10
    SubObject sub;                // +0x20
};

void hkbSymbolIdMap_dtor(Holder* self)
{
    hkMapBase_clearAndDeallocate_hkMap(&self->sub, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(&self->sub);
    self->values.~HkArray();
    self->hkBaseObject::~hkBaseObject();
}
}   // namespace ns_hkbSymbolIdMap_dtor

// @f4 0x1416f90c0
namespace ns_hkArrayBase_short_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkArrayBase_short_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkArrayBase_short_operator_new

// @f4 0x1416f90f0
namespace ns_hkArrayBase_int_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkArrayBase_int_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkArrayBase_int_operator_new

// @f4 0x1416f9120
namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkPointerMap_int_short_hkContainerHeapAllocator_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkPointerMap_int_short_hkContainerHeapAllocator_operator_new

// @f4 0x1416f9160
namespace ns_hkbBehaviorGraph_GlobalTransitionData_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbBehaviorGraph_GlobalTransitionData_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbBehaviorGraph_GlobalTransitionData_operator_new

// @f4 0x1416f9190
namespace ns_hkbSymbolIdMap_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbSymbolIdMap_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbSymbolIdMap_operator_new

// @f4 0x1416f91d0
namespace ns_hkbSymbolIdMap_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbSymbolIdMap_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbSymbolIdMap_operator_delete

// @f4 0x1416f9220
namespace ns_BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object2* BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton(Object2* apArg1, Object* apArg2)
{
    if ((void*)apArg2->m0 != (void*)apArg1->m0)
    {
        void* value3 = apArg2->m0;
        void* value4 = apArg1->m0;
        if (apArg2->m0 != 0)
        {
            void* value = apArg2->m0;
            void* value2 = apArg1->m0;
            HkAddReference(apArg2->m0);
            value3 = value;
            value4 = value2;
        }
        apArg1->m0 = value3;
        if (value4 != 0)
        {
            HkRemoveReference(value4);
        }
    }
    return apArg1;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSBehaviorGraphSwapSingleton

// @f4 0x1416f92b0
namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_operator_assign_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData {
// src: Havok (hkReferencedObject: reference count in the low 16 bits of the dword at 0x08, size in the high 16 bits;
// size 0 means not reference counted; deleteThisReferencedObject in slot 3)
class hkReferencedObject_1416f92b0
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThisReferencedObject(); // slot 3

    void AddReference()
    {
        if (memSize != 0)
        {
            long old;
            do
            {
                old = countAndSize;
            } while (_InterlockedCompareExchange(&countAndSize, ((old + 1) ^ old) & 0xFFFF ^ old, old) != old);
        }
    }
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long old;
            long updated;
            do
            {
                old = countAndSize;
                updated = ((old - 1) ^ old) & 0xFFFF ^ old;
            } while (_InterlockedCompareExchange(&countAndSize, updated, old) != old);
            if ((uint16_t)updated == 0)
                DeleteThisReferencedObject();
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: Havok (hkRefPtr)
struct hkRefPtr_1416f92b0
{
    void hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_operator_assign(const hkRefPtr_1416f92b0& other);

    hkReferencedObject_1416f92b0* object;
};

// operator=: takes a reference to the other object, drops the old one.
void hkRefPtr_1416f92b0::hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_operator_assign(const hkRefPtr_1416f92b0& other)
{
    if (other.object)
        other.object->AddReference();
    if (object)
        object->RemoveReference();
    object = other.object;

}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_operator_assign_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData

// @f4 0x1416f9350
namespace ns_hkRefPtr_hkbStateMachine_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hkbStateMachine_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbStateMachine_operator_assign

// @f4 0x1416f9760
namespace ns_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void SymbolMapCollection_dtor(void*, int);

void* BSTTuple_hkbBehaviorGraph_SymbolMapCollection_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    SymbolMapCollection_dtor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTTuple_hkbBehaviorGraph_SymbolMapCollection_scalar_deleting_dtor

// @f4 0x1416f97c0
namespace ns_CleanupQueue_scalar_deleting_dtor_BSBehaviorGraphSwapSingleton {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_BSBehaviorGraphSwapSingleton(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_BSBehaviorGraphSwapSingleton(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_BSBehaviorGraphSwapSingleton(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_BSBehaviorGraphSwapSingleton

// @f4 0x1416f9820
namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_1416f9820 {
    hkRefPtr_1416f9820& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
hkRefPtr_1416f9820& hkRefPtr_1416f9820::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_dtor

// @f4 0x1416f9890
namespace ns_BSBehaviorGraphSwapSingleton_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSBehaviorGraphSwapSingleton (src: RTTI)
struct BSBehaviorGraphSwapSingleton {
    const void* const* vtable;
    const void* const* vtableIBehaviorGraphSymbolSwapSingleton;
};

// src: RTTI vtable ??_7BSBehaviorGraphSwapSingleton@@6B@
extern const void* const BSBehaviorGraphSwapSingleton_vftable[];
// src: RTTI vtable ??_7BSBehaviorGraphSwapSingleton@@6BIBehaviorGraphSymbolSwapSingleton@@@
extern const void* const BSBehaviorGraphSwapSingleton_vftable_2[];
extern void* BSTSingletonSDMBase_pinstanceS_100;
void IBehaviorGraphSymbolSwapSingleton_dtor(void* object);
void IBehaviorGraphSwapSingleton_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSBehaviorGraphSwapSingleton vtable)
BSBehaviorGraphSwapSingleton* BSBehaviorGraphSwapSingleton_ScalarDeletingDestructor(BSBehaviorGraphSwapSingleton* object, uint32_t flags)
{
    object->vtable = BSBehaviorGraphSwapSingleton_vftable;
    object->vtableIBehaviorGraphSymbolSwapSingleton = BSBehaviorGraphSwapSingleton_vftable_2;
    BSTSingletonSDMBase_pinstanceS_100 = 0;
    IBehaviorGraphSymbolSwapSingleton_dtor(&object->vtableIBehaviorGraphSymbolSwapSingleton);
    IBehaviorGraphSwapSingleton_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSBehaviorGraphSwapSingleton_scalar_deleting_dtor

// @f4 0x1416f9920
namespace ns_BShkbAnimationGraphSwapData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BShkbAnimationGraphSwapData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BShkbAnimationGraphSwapData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BShkbAnimationGraphSwapData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BShkbAnimationGraphSwapData_scalar_deleting_dtor

// @f4 0x1416f9980
namespace ns_BehaviorGraphSwapData_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    unsigned char m40; // +0x40
    unsigned char m41; // +0x41
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_328;
void* BSTArray_dtor_BSBehaviorGraphSwapSingleton(void*);
void* BSSubBehaviorGraphSingleton_RemoveSubGraph(void*, Object*);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* BehaviorGraphSwapData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m40 > 0 || apArg1->m41 != 0)
    {
        BSSubBehaviorGraphSingleton_RemoveSubGraph(BSTSingletonSDMBase_pinstanceS_328, apArg1);
    }
    BSTArray_dtor_BSBehaviorGraphSwapSingleton(&apArg1->m10);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BehaviorGraphSwapData_scalar_deleting_dtor

// @f4 0x1416f9a00
namespace ns_hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_dtor {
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

extern void hkbBehaviorGraph_GlobalTransitionData_dtor(hkReferencedObject* self);

void* hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbBehaviorGraph_GlobalTransitionData_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x60);
    }
    return self;
}
}   // namespace ns_hkbBehaviorGraph_GlobalTransitionData_scalar_deleting_dtor

// @f4 0x1416f9a60
namespace ns_IBehaviorGraphSwapSingleton_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IBehaviorGraphSwapSingleton_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IBehaviorGraphSwapSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IBehaviorGraphSwapSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IBehaviorGraphSwapSingleton_scalar_deleting_dtor

// @f4 0x1416f9ac0
namespace ns_IBehaviorGraphSymbolSwapSingleton_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IBehaviorGraphSymbolSwapSingleton_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IBehaviorGraphSymbolSwapSingleton_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IBehaviorGraphSymbolSwapSingleton_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IBehaviorGraphSymbolSwapSingleton_scalar_deleting_dtor

// @f4 0x1416f9b20
namespace ns_SubGraphCharacterPropertySymbolMap_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

extern void hkbSymbolIdMap_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* SubGraphCharacterPropertySymbolMap_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbSymbolIdMap_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace ns_SubGraphCharacterPropertySymbolMap_scalar_deleting_dtor

// @f4 0x1416f9b80
namespace ns_SubGraphEventSymbolMap_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

extern void hkbSymbolIdMap_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* SubGraphEventSymbolMap_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbSymbolIdMap_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace ns_SubGraphEventSymbolMap_scalar_deleting_dtor

// @f4 0x1416f9be0
namespace ns_SubGraphVariableSymbolMap_scalar_deleting_dtor {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

extern void hkbSymbolIdMap_dtor(hkReferencedObject* self);   // the class's destructor, out of line

// scalar deleting destructor of a Havok referenced object (HK_DECLARE_CLASS_ALLOCATOR delete)
void* SubGraphVariableSymbolMap_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbSymbolIdMap_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x50);
    }
    return self;
}
}   // namespace ns_SubGraphVariableSymbolMap_scalar_deleting_dtor

// @f4 0x1416f9c40
namespace ns_hkbSymbolIdMap_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0xa];
    unsigned short ma; // +0xa
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
void* hkbSymbolIdMap_dtor(void*, int);

void* hkbSymbolIdMap_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    hkbSymbolIdMap_dtor(apArg1, apArg2);
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2* result2 = (Object2*)((Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace ns_hkbSymbolIdMap_scalar_deleting_dtor

// @f4 0x1416f9cd0
namespace ns_BSTArray_Add_BSTTuple_hkbBehaviorGraph_SymbolMapCollection {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern const unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];

// src: PDB 1.10.155
struct SubGraphCharacterPropertySymbolMap;

// src: PDB 1.10.155
struct SymbolMapCollection {
    void* spEventSymbolMap;
    void* spVariableSymbolMap;
    SubGraphCharacterPropertySymbolMap* spCharacterPropertySymbolMap;
};

// src: PDB 1.10.155
struct SymbolMapTuple {
    const void* First;
    SymbolMapCollection Second;
};

extern "C" void SymbolMapCollection_ctor_SymbolMapCollection(SymbolMapCollection* dest, const SymbolMapCollection& src);

// src: PDB 1.10.155
struct SmallArrayCore {
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155
template <int N>
class BSTSmallArrayHeapAllocator {
public:
    union {
        SmallArrayCore Core;
        unsigned char BufferSpaceExtension[40];
    } ExtendedBuffer;
};

// src: PDB 1.10.155
struct SymbolMapArray : BSTSmallArrayHeapAllocator<32>, BSTArrayBase {
};

uint32_t BSTArray_Add_BSTTuple_hkbBehaviorGraph_SymbolMapCollection(SymbolMapArray* thisPtr, const SymbolMapTuple& value)  // src: PDB 1.10.155
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<32>> functor(thisPtr);
    uint32_t index = thisPtr->BSTArrayBase::AddUninitialized(
        functor, thisPtr->ExtendedBuffer.Core.uiAllocSize, sizeof(SymbolMapTuple));
    *reinterpret_cast<const void**>(&functor) = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFFu)
    {
        SmallArrayCore& core = thisPtr->ExtendedBuffer.Core;
        void* storage = core.uiUsingInternalBuffer ? static_cast<void*>(&core.Buffer) : core.Buffer.pExternal;
        SymbolMapTuple* element = reinterpret_cast<SymbolMapTuple*>(
            static_cast<unsigned char*>(storage) + index * sizeof(SymbolMapTuple));
        if (element != nullptr)
        {
            element->First = value.First;
            SymbolMapCollection_ctor_SymbolMapCollection(&element->Second, value.Second);
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_hkbBehaviorGraph_SymbolMapCollection

// @f4 0x1416f9d70
namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_BSBehaviorGraphSwapSingleton {
void* BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_BSBehaviorGraphSwapSingleton(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_unsigned_int_BSTObjectArenaScrapAlloc_32_Add_BSBehaviorGraphSwapSingleton

// @f4 0x1416f9da0
namespace ns_BSTObjectArena_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData {
class Shared
{
public:
    char pad00[8];
    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }
};

struct Ref
{
    Shared* object;
};

struct Pool
{
    char pad00[0x30];
    int count;                      // 0x30
};

void* PoolAlloc(Pool* pool);

int BSTObjectArena_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(Pool* pool, Ref* ref)
{
    Ref* slot = (Ref*)PoolAlloc(pool);
    if (slot)
    {
        Shared* p = ref->object;
        if (p)
            p->AddRef();
        slot->object = ref->object;
    }
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData

// @f4 0x1416f9e00
namespace ns_CleanupQueue_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData {
// CleanupQueue_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push(void* object, void* argument);
extern __declspec(thread) int etMemContextS_2;

void CleanupQueue_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(char* object, void* argument)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x73;
    QueueWithOverflow_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_64_Push(object + 0x80, argument);
    etMemContextS_2 = previous;
}
}   // namespace ns_CleanupQueue_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData

// @f4 0x1416f9e50
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 128 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[128];
    char pad400[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* item)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0x7f) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0x7f] = item;
    long published = ring->publishIndex;
    while (ring->slots[published & 0x7f]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData

// @f4 0x1416f9f10
namespace ns_BSTArray_AddUninitialized_BSBehaviorGraphSwapSingleton {
uint64_t BSTArrayBase_AddUninitialized(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable[];

uint64_t BSTArray_AddUninitialized_BSBehaviorGraphSwapSingleton(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_32_vftable);
    const uint64_t callResult1 = BSTArrayBase_AddUninitialized((arg1 + 0x28), reinterpret_cast<uintptr_t>(&localState1), (value1 & ~(1u << 31)), 0x20);
    return callResult1;
}
}   // namespace ns_BSTArray_AddUninitialized_BSBehaviorGraphSwapSingleton

// @f4 0x1416f9f50
namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_BehaviorGraphSwapData;  // `anonymous_namespace'::BehaviorGraphSwapData

// BSTArray<`anonymous_namespace'::BehaviorGraphSwapData, BSTArrayHeapAllocator>
struct Anonymous_namespace_BehaviorGraphSwapDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_BehaviorGraphSwapDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 72  /* sizeof(`anonymous_namespace'::BehaviorGraphSwapData) */);
}
}   // namespace ns_BSTArray_BehaviorGraphSwapData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1416f9f90
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
    uint8_t pad201[0x5ff];
    unsigned char m800; // +0x800
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};


void* BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(void*, Object3*);
Object3* BSTLocklessQueue_PtrMultiProdCons_Next_BSBehaviorGraphSwapSingleton(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionData>,128,0>,hkRefPtr<hkbBehaviorGraph::GlobalTrans in the 2019 PC symbols; placeholder name kept (template: BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<hkRefPtr<hkbBehaviorGraph::GlobalTransitionD)
bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(Object* apArg1, Object2* apArg2)
{
    Object3* result = (Object3*)(BSTLocklessQueue_PtrMultiProdCons_Next_BSBehaviorGraphSwapSingleton(&apArg1->m800, apArg2));
    if (result == 0)
    {
        return 0;
    }
    if (apArg2->m0 != 0)
    {
        HkAddReference(apArg2->m0);
    }
    if (result->m0 != 0)
    {
        HkRemoveReference(result->m0);
    }
    result->m0 = apArg2->m0;
    BSTLocklessQueue_PtrMultiProdCons_Add_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData(&apArg1->m200, result);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_hkRefPtr_hkbBehaviorGraph_GlobalTransitionData
