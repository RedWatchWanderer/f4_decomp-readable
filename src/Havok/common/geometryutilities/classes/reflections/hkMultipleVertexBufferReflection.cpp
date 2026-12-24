// Functions of Havok/common/geometryutilities/classes/reflections/hkMultipleVertexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0b40
namespace ns_finishLoadedObjecthkMultipleVertexBufferVertexBufferInfo {
// Does nothing (an empty override or callback).
void finishLoadedObjecthkMultipleVertexBufferVertexBufferInfo()
{
}
}   // namespace ns_finishLoadedObjecthkMultipleVertexBufferVertexBufferInfo

// @f4 0x141df0b50
namespace ns_cleanupLoadedObjecthkMultipleVertexBufferVertexBufferInfo {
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

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void cleanupLoadedObjecthkMultipleVertexBufferVertexBufferInfo(SharedObject** slot)
{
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
    *slot = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkMultipleVertexBufferVertexBufferInfo

// @f4 0x141df0bc0
namespace ns_cleanupLoadedObjecthkMultipleVertexBufferElementInfo {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMultipleVertexBufferElementInfo()
{
}
}   // namespace ns_cleanupLoadedObjecthkMultipleVertexBufferElementInfo

// @f4 0x141df0bd0
namespace ns_cleanupLoadedObjecthkMultipleVertexBufferLockedElement {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkMultipleVertexBufferLockedElement()
{
}
}   // namespace ns_cleanupLoadedObjecthkMultipleVertexBufferLockedElement

// @f4 0x141df0be0
namespace ns_finishLoadedObjecthkMultipleVertexBuffer {
void hkMultipleVertexBuffer_ctor(void* apThis);

void finishLoadedObjecthkMultipleVertexBuffer(void* apThis)
{
	if (apThis)
		hkMultipleVertexBuffer_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkMultipleVertexBuffer

// @f4 0x141df0c00
namespace ns_cleanupLoadedObjecthkMultipleVertexBuffer {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthkMultipleVertexBuffer();
};

// Calls virtual function 0 with 0.
void Object::cleanupLoadedObjecthkMultipleVertexBuffer()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthkMultipleVertexBuffer

// @f4 0x141df0c10
namespace ns_getVtablehkMultipleVertexBuffer {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x158];
};

void hkMultipleVertexBuffer_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkMultipleVertexBuffer()
{
    Result result;
    hkMultipleVertexBuffer_ctor(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehkMultipleVertexBuffer

// @f4 0x141df0c40
namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_dtor {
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

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkMultipleVertexBuffer_VertexBufferInfo_dtor(SharedObject** slot)
{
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
    *slot = nullptr;
}
}   // namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_dtor

// @f4 0x141df0cc0
namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_operator_delete {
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkMultipleVertexBuffer_VertexBufferInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_operator_delete

// @f4 0x141df0d00
namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_scalar_deleting_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct VertexBufferInfo;
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct VertexBufferInfo
{
    void* m0; // +0x0
};

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void vf1();
    virtual void blockFree(VertexBufferInfo*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void blockFree();
    virtual void vf3();
    unsigned int m8; // +0x8
};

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

// src: PC_PDB_2019 0x141df0d00 (hkMultipleVertexBuffer::VertexBufferInfo scalar deleting destructor)
VertexBufferInfo* VertexBufferInfo_ScalarDeletingDestructor(VertexBufferInfo* self, int flags)
{
    if (self->m0 != 0)
    {
        HkRemoveReference(self->m0);
    }
    self->m0 = 0;
    if ((flags & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m_heap->blockFree(self, 0x18);
    }
    return self;
}
}   // namespace ns_hkMultipleVertexBuffer_VertexBufferInfo_scalar_deleting_dtor

// @f4 0x142b06490
namespace ns_init_hkMultipleVertexBufferClass {
extern const char hkMultipleVertexBuffer_Members[];
extern unsigned char hkMeshVertexBufferClass[];
extern unsigned char hkMultipleVertexBufferClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferClass()
{
    hkClass_ctor(hkMultipleVertexBufferClass, "hkMultipleVertexBuffer", hkMeshVertexBufferClass, 352, 0, 0, 0, 0, hkMultipleVertexBuffer_Members, 11, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMultipleVertexBufferClass

// @f4 0x142b06500
namespace ns_init_hkMultipleVertexBufferElementInfoClass {
extern unsigned char hkMultipleVertexBuffer_ElementInfoClass_Members[];
extern unsigned char hkMultipleVertexBufferElementInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferElementInfoClass()
{
    hkClass_ctor(hkMultipleVertexBufferElementInfoClass, "hkMultipleVertexBufferElementInfo", 0, 2, 0, 0, 0, 0, hkMultipleVertexBuffer_ElementInfoClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMultipleVertexBufferElementInfoClass

// @f4 0x142b06560
namespace ns_init_hkMultipleVertexBufferLockedElementClass {
extern unsigned char hkMultipleVertexBuffer_LockedElementClass_Members[];
extern unsigned char hkMultipleVertexBufferLockedElementClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferLockedElementClass()
{
    hkClass_ctor(hkMultipleVertexBufferLockedElementClass, "hkMultipleVertexBufferLockedElement", 0, 7, 0, 0, 0, 0, hkMultipleVertexBuffer_LockedElementClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMultipleVertexBufferLockedElementClass

// @f4 0x142b065c0
namespace ns_init_hkMultipleVertexBufferTypeInfo {
extern const void* hkMultipleVertexBufferTypeInfo;
extern const void* hkMultipleVertexBufferTypeInfo_m_scopedName;
extern void (*hkMultipleVertexBufferTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkMultipleVertexBufferTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkMultipleVertexBufferTypeInfo_m_vtable;
extern unsigned __int64 hkMultipleVertexBufferTypeInfo_m_size;
extern char str_hkMultipleVertexBuffer[];
extern char str_hkMultipleVertexBuffer_2[];
void* getVtablehkMultipleVertexBuffer();
void finishLoadedObjecthkMultipleVertexBuffer();
void cleanupLoadedObjecthkMultipleVertexBuffer();

void init_hkMultipleVertexBufferTypeInfo()
{
	void* pResult = getVtablehkMultipleVertexBuffer();
	hkMultipleVertexBufferTypeInfo = str_hkMultipleVertexBuffer;
	hkMultipleVertexBufferTypeInfo_m_scopedName = str_hkMultipleVertexBuffer_2;
	hkMultipleVertexBufferTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkMultipleVertexBuffer;
	hkMultipleVertexBufferTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMultipleVertexBuffer;
	hkMultipleVertexBufferTypeInfo_m_vtable = pResult;
	hkMultipleVertexBufferTypeInfo_m_size = 0x160;
}
}   // namespace ns_init_hkMultipleVertexBufferTypeInfo

// @f4 0x142b06620
namespace ns_init_hkMultipleVertexBufferVertexBufferInfoClass {
extern unsigned char hkMultipleVertexBuffer_VertexBufferInfoClass_Members[];
extern unsigned char hkMultipleVertexBufferVertexBufferInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMultipleVertexBufferVertexBufferInfoClass()
{
    hkClass_ctor(hkMultipleVertexBufferVertexBufferInfoClass, "hkMultipleVertexBufferVertexBufferInfo", 0, 24, 0, 0, 0, 0, hkMultipleVertexBuffer_VertexBufferInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMultipleVertexBufferVertexBufferInfoClass
