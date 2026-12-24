// Functions of Havok/physics/physics/classes/reflections/hknpMaterialPaletteReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e066e0
namespace ns_hknpMaterialPalette_staticClass {
extern unsigned char hknpMaterialPaletteClass[];

void* hknpMaterialPalette_staticClass()
{
    return hknpMaterialPaletteClass;
}
}   // namespace ns_hknpMaterialPalette_staticClass

// @f4 0x141e066f0
namespace ns_finishLoadedObjecthknpMaterialPalette {
extern uint8_t hknpMaterialPalette_vftable;

void finishLoadedObjecthknpMaterialPalette(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpMaterialPalette_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpMaterialPalette

// @f4 0x141e06710
namespace ns_cleanupLoadedObjecthknpMaterialPalette {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpMaterialPalette(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpMaterialPalette

// @f4 0x141e06720
namespace ns_getVtablehknpMaterialPalette {
extern unsigned char hknpMaterialPalette_vftable[];

void* getVtablehknpMaterialPalette()
{
    return hknpMaterialPalette_vftable;
}
}   // namespace ns_getVtablehknpMaterialPalette

// @f4 0x141e068f0
namespace ns_hknpMaterialPalette_dtor {
// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes) throw();
};

// hkContainerHeapAllocator::s_alloc
class hkContainerHeapAllocatorImpl : public hkMemoryAllocator
{
public:
    virtual ~hkContainerHeapAllocatorImpl();
};
extern hkContainerHeapAllocatorImpl hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkBaseObject)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}
    virtual const void* getClassType() const;
    virtual void __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const throw();  // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable long m_countAndSize;  // 08
        struct
        {
            short m_referenceCount;            // 08
            unsigned short m_memSizeAndFlags;  // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// src: Havok (hkArrayUtil::destruct)
namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            t[i].~T();
    }
}

// src: Havok (hkArray layout and flags)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    __forceinline ~hkArray() { clearAndDeallocate(); }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    __forceinline void releaseMemory()
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    }

    __forceinline void clearAndDeallocate()
    {
        clear();
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkStringPtr)
class hkStringPtr
{
public:
    ~hkStringPtr() throw();

    const char* m_stringAndFlag;
};

class hknpMaterial : public hkReferencedObject
{
};

// src: Havok (hknpMaterialDescriptor, 24 bytes)
struct hknpMaterialDescriptor
{
    hkStringPtr m_name;                   // 00
    hkRefPtr<hknpMaterial> m_material;    // 08
    unsigned short m_materialId;          // 10
};

// src: PC_PDB_2019 (class hknpMaterialPalette, 32 bytes)
class __declspec(novtable) hknpMaterialPalette : public hkReferencedObject
{
public:
    virtual ~hknpMaterialPalette() throw();

    hkArray<hknpMaterialDescriptor, hkContainerHeapAllocator> m_entries;  // 10
};

// src: PC_PDB_2019 0x141e068f0
hknpMaterialPalette::~hknpMaterialPalette() throw()
{
}
}   // namespace ns_hknpMaterialPalette_dtor

// @f4 0x141e069e0
namespace ns_hknpMaterialPalette_operator_delete {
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

void hknpMaterialPalette_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpMaterialPalette_operator_delete

// @f4 0x141e06a30
namespace ns_hknpMaterialPalette_scalar_deleting_dtor {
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

extern void hknpMaterialPalette_dtor(hkReferencedObject* self);

void* hknpMaterialPalette_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hknpMaterialPalette_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hknpMaterialPalette_scalar_deleting_dtor

// @f4 0x142b114a0
namespace ns_init_hknpMaterialPaletteClass {
extern unsigned char hknpMaterialPalette_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpMaterialPaletteClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMaterialPaletteClass()
{
    hkClass_ctor(hknpMaterialPaletteClass, "hknpMaterialPalette", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hknpMaterialPalette_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpMaterialPaletteClass

// @f4 0x142b11510
namespace ns_init_hknpMaterialPaletteTypeInfo {
extern const char* hknpMaterialPaletteTypeInfo;
extern const char* hknpMaterialPaletteTypeInfo_m_scopedName;
extern void* hknpMaterialPaletteTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpMaterialPaletteTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpMaterialPaletteTypeInfo_m_vtable;
extern unsigned __int64 hknpMaterialPaletteTypeInfo_m_size;
void* getVtablehknpMaterialPalette();
void finishLoadedObjecthknpMaterialPalette(void* apObject);
void cleanupLoadedObjecthknpMaterialPalette(void* apObject);

void init_hknpMaterialPaletteTypeInfo()
{
	void* pType = getVtablehknpMaterialPalette();
	hknpMaterialPaletteTypeInfo = "hknpMaterialPalette";
	hknpMaterialPaletteTypeInfo_m_scopedName = "!hknpMaterialPalette";
	hknpMaterialPaletteTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpMaterialPalette;
	hknpMaterialPaletteTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpMaterialPalette;
	hknpMaterialPaletteTypeInfo_m_vtable = pType;
	hknpMaterialPaletteTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpMaterialPaletteTypeInfo
