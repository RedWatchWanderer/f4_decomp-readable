// Functions of Havok/common/base/system/io/iarchive/hkIArchive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141941100
namespace ns_hkIArchive_ctor_hkStreamReader_hkBool {
// src: PC_PDB_2019 0x141941100
class hkBool
{
public:
    char m_bool;
};

extern void* hkIArchive_vftable; // hkIArchive vtable (unnamed in the symbol map)

// hkBaseObject's vtable pointer is written by hand because the game's vtable has no symbol.
class hkReferencedObject
{
public:
    hkReferencedObject(void** vtable) : m_countAndSize(0xFFFF0001) { vtbl = vtable; }
    void** vtbl;
    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            for (;;)
            {
                long old = m_countAndSize;
                long updated = ((old + 1) ^ old) & 0xFFFF ^ old;
                if (_InterlockedCompareExchange(&m_countAndSize, updated, old) == old)
                    break;
            }
        }
    }
    union
    {
        mutable volatile long m_countAndSize; // 0x08
        struct
        {
            unsigned short m_referenceCount;  // 0x08
            unsigned short m_memSizeAndFlags; // 0x0A
        };
    };
};

class hkStreamReader : public hkReferencedObject
{
};

template <class T> class hkRefPtr
{
public:
    hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    T* m_pntr;
};

class hkIArchive : public hkReferencedObject
{
public:
    hkIArchive(hkStreamReader* sb, hkBool bs);
    hkRefPtr<hkStreamReader> m_streamReader;
    hkBool m_byteSwap;
};

hkIArchive::hkIArchive(hkStreamReader* sb, hkBool bs) : hkReferencedObject(&hkIArchive_vftable), m_streamReader(sb), m_byteSwap(bs)
{
}
}   // namespace ns_hkIArchive_ctor_hkStreamReader_hkBool

// @f4 0x141941200
namespace ns_hkIArchive_ctor_void_int_hkBool {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkIArchive_vftable[];
void* hkMemoryStreamReader_ctor(void*, void*, int, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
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

Object* hkIArchive_ctor_void_int_hkBool(Object* apArg1, void* apArg2, int apArg3, unsigned char apArg4)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkIArchive_vftable;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = apArg4;
    Object2* result = (Object2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m58->vf1(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkMemoryStreamReader_ctor(result2, apArg2, apArg3, 0 + 2);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace ns_hkIArchive_ctor_void_int_hkBool

// @f4 0x141941360
namespace ns_hkIArchive_readArrayFloat32 {
class hkStreamReader;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
};

class hkIArchive : public hkReferencedObject {
public:
    void readArrayGeneric(void* buf, int elemsize, int nelem);
    void readArrayFloat32(double* buf, int nelem);

    hkStreamReader* m_streamReader;
    char m_byteSwap;
};

// src: PC_PDB_2019 0x141941360
void hkIArchive::readArrayFloat32(double* buf, int nelem)
{
    for (int i = 0; i < nelem; ++i) {
        float f;
        readArrayGeneric(&f, sizeof(float), 1);
        buf[i] = f;
    }
}
}   // namespace ns_hkIArchive_readArrayFloat32

// @f4 0x1419413e0
namespace ns_hkIArchive_readArrayGeneric {
// src: PC_PDB_2019 0x1419413e0

class hkStreamReader {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int read(void* buf, int nbytes);
};

class hkIArchive {
public:
    void readArrayGeneric(void* array, int elemSize, int numElem);

    uint8_t m_unk00[0x10];
    hkStreamReader* m_streamReader;
    uint8_t m_byteSwap;
};

static inline void swapBytes(uint8_t& a, uint8_t& b) {
    uint8_t tmp = a;
    a = b;
    b = tmp;
}

void hkIArchive::readArrayGeneric(void* array, int elemSize, int numElem) {
    m_streamReader->read(array, elemSize * numElem);
    if (m_byteSwap) {
        switch (elemSize) {
        case 2: {
            uint8_t* p = (uint8_t*)array;
            for (int i = 0; i < numElem; ++i, p += 2) {
                swapBytes(p[0], p[1]);
            }
            break;
        }
        case 4: {
            uint8_t* p = (uint8_t*)array;
            for (int i = 0; i < numElem; ++i, p += 4) {
                swapBytes(p[0], p[3]);
                swapBytes(p[1], p[2]);
            }
            break;
        }
        case 8: {
            uint8_t* p = (uint8_t*)array;
            for (int i = 0; i < numElem; ++i, p += 8) {
                swapBytes(p[0], p[7]);
                swapBytes(p[1], p[6]);
                swapBytes(p[2], p[5]);
                swapBytes(p[3], p[4]);
            }
            break;
        }
        }
    }
}
}   // namespace ns_hkIArchive_readArrayGeneric

// @f4 0x141941500
namespace ns_hkIArchive_readRaw {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hkIArchive_readRaw(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace ns_hkIArchive_readRaw

// @f4 0x141941520
namespace ns_hkIArchive_isOk {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual Object3* vf4(void*);
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    unsigned char m0; // +0x0
};


void* hkIArchive_isOk(Object* apArg1, Object4* apArg2)
{
    __int64 tmp;
    if (apArg1->m10 != 0)
    {
        if (apArg1->m10->vf4(&tmp)->m0 != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkIArchive_isOk

// @f4 0x141941560
namespace ns_hkIArchive_getStreamReader {
// hkIArchive_getStreamReader: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkIArchive_getStreamReader(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkIArchive_getStreamReader

// @f4 0x141941570
namespace ns_hkIArchive_setStreamReader {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline void addReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue + 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
        }
    }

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
    __forceinline void operator=(T* e)
    {
        if (e)
        {
            e->addReference();
        }
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = e;
    }

    T* m_pntr;
};

class hkStreamReader : public hkReferencedObject
{
};

class hkIArchive : public hkReferencedObject
{
public:
    void setStreamReader(hkStreamReader* newBuf);


    hkRefPtr<hkStreamReader> m_streamReader;
};

// src: PC_PDB_2019 0x141941570
void hkIArchive::setStreamReader(hkStreamReader* newBuf)
{
    m_streamReader = newBuf;
}
}   // namespace ns_hkIArchive_setStreamReader

// @f4 0x141941610
namespace ns_hkIArchive_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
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
    hkMemoryAllocator* m_heap;   // 58
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};
class hkIArchive : public hkReferencedObject {
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x141941610 (HK_DECLARE_CLASS_ALLOCATOR sized delete)
void hkIArchive::operator delete(void* p, size_t nbytes) {
    hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
    hkMemoryRouter::getInstance().heap().blockFree(p, (b->m_memSizeAndFlags == 0xffff) ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
}
}   // namespace ns_hkIArchive_operator_delete

// @f4 0x141941660
namespace ns_hkIArchive_scalar_deleting_dtor {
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

extern void hkIArchive_dtor(hkReferencedObject* self);

void* hkIArchive_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkIArchive_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkIArchive_scalar_deleting_dtor
