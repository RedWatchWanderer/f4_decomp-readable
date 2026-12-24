// Functions of Havok/common/base/system/io/oarchive/hkOArchive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <algorithm>
#include <string.h>
#include <new>

// @f4 0x1417c5600
namespace ns_hkOArchive_ctor_hkStreamWriter_hkBool {
class hkOArchive : public hkReferencedObject
{
public:
    hkOArchive(hkStreamWriter* sw, hkBool bs);

private:
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// src: PC_PDB_2019 0x1417c5600
hkOArchive::hkOArchive(hkStreamWriter* sw, hkBool bs) : m_writer(sw), m_byteSwap(bs)
{
}
}   // namespace ns_hkOArchive_ctor_hkStreamWriter_hkBool

// @f4 0x1417c57e0
namespace ns_hkOArchive_ctor_hkArray_char_hkContainerHeapAllocator_hkBool {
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
extern unsigned char hkOArchive_vftable[];
void* hkArrayStreamWriter_ctor(void*, void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int, void*, unsigned char);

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

Object* hkOArchive_ctor_hkArray_char_hkContainerHeapAllocator_hkBool(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkOArchive_vftable;
    (&apArg1->m10)[0] = 0;
    apArg1->m18 = apArg3;
    Object2* result = (Object2*)(TlsGetValue(hkMemoryRouter_s_memoryRouter, apArg2, apArg3));
    void* result2 = result->m58->vf1(0 + 0x28);
    void* value4 = 0;
    if (result2 != 0)
    {
        void* result3 = hkArrayStreamWriter_ctor(result2, apArg2, 0 + 1);
        value4 = result3;
    }
    if (apArg1->m10 != 0 && (void*)apArg1->m10 != (void*)value4)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = value4;
    return apArg1;
}
}   // namespace ns_hkOArchive_ctor_hkArray_char_hkContainerHeapAllocator_hkBool

// @f4 0x1417c5920
namespace ns_hkOArchive_write8 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_memSizeAndFlags;
    int16_t m_referenceCount;
};
class hkStreamWriter : public hkReferencedObject {
public:
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int write(const void* buf, int nbytes);
};
template <class T> class hkRefPtr { public: T* operator->() const { return m_pntr; } T* m_pntr; };
class hkOArchive : public hkReferencedObject {
public:
    void write8u(uint8_t u);
    hkRefPtr<hkStreamWriter> m_writer;   // 10
    bool m_byteSwap;                     // 18
};

// src: PC_PDB_2019 0x1417c5920
void hkOArchive::write8u(uint8_t u) {
    m_writer->write(&u, 1);
}
}   // namespace ns_hkOArchive_write8

// @f4 0x1417c5950
namespace ns_hkOArchive_write8u {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void hkOArchive_write8u(int64_t argument1,uint8_t argument2)
{

  ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x10) + 0x28)))((uint64_t)(*(int64_t **)(argument1 + 0x10)), (uint64_t)(&argument2), (uint64_t)(1));
  return;
}
}   // namespace ns_hkOArchive_write8u

// @f4 0x1417c5980
namespace ns_hkOArchive_write16 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const *, int, int);
};

void hkOArchive_write16(hkOArchive* archive, uint16_t value)
{
    archive->writeArrayGeneric(&value, 2, 1);
}
}   // namespace ns_hkOArchive_write16

// @f4 0x1417c59b0
namespace ns_hkOArchive_write16u {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const *, int, int);
};

void hkOArchive_write16u(hkOArchive* archive, uint16_t value)
{
    archive->writeArrayGeneric(&value, 2, 1);
}
}   // namespace ns_hkOArchive_write16u

// @f4 0x1417c59e0
namespace ns_hkOArchive_write32 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const * data, int count, int size);
};

void hkOArchive_write32(hkOArchive * object, int value)
{
    object->writeArrayGeneric(&value, 4, 1);
}
}   // namespace ns_hkOArchive_write32

// @f4 0x1417c5a10
namespace ns_hkOArchive_write32u {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const * data, int count, int size);
};

void hkOArchive_write32u(hkOArchive * object, int value)
{
    object->writeArrayGeneric(&value, 4, 1);
}
}   // namespace ns_hkOArchive_write32u

// @f4 0x1417c5a40
namespace ns_hkOArchive_write64 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const* data, int count, int elementSize);
};

void hkOArchive_write64(void* object, void const* value)
{
    ((hkOArchive*)object)->writeArrayGeneric(&value, 8, 1);
}
}   // namespace ns_hkOArchive_write64

// @f4 0x1417c5a70
namespace ns_hkOArchive_write64u {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkOArchive
{
public:
    void writeArrayGeneric(void const* data, int count, int elementSize);
};

void hkOArchive_write64u(void* object, void const* value)
{
    ((hkOArchive*)object)->writeArrayGeneric(&value, 8, 1);
}
}   // namespace ns_hkOArchive_write64u

// @f4 0x1417c5aa0
namespace ns_hkOArchive_writeFloat32 {
void hkOArchive_writeArrayGeneric(void*,double*,int,int);

void hkOArchive_writeFloat32(void* owner, float value)
{
    hkOArchive_writeArrayGeneric(owner, (double*)&value, 4, 1);
}
}   // namespace ns_hkOArchive_writeFloat32

// @f4 0x1417c5ad0
namespace ns_hkOArchive_writeDouble64 {
void hkOArchive_writeArrayGeneric(void* owner, double* value, int count, int flags);

void hkOArchive_writeDouble64(void* owner, double value)
{
    hkOArchive_writeArrayGeneric(owner, &value, 8, 1);
}
}   // namespace ns_hkOArchive_writeDouble64

// @f4 0x1417c5b60
namespace ns_hkOArchive_writeArray16u {
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArray16u(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 2, apArg3);
}
}   // namespace ns_hkOArchive_writeArray16u

// @f4 0x1417c5b80
namespace ns_hkOArchive_writeArray32 {
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArray32(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 4, apArg3);
}
}   // namespace ns_hkOArchive_writeArray32

// @f4 0x1417c5ba0
namespace ns_hkOArchive_writeArray32u {
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArray32u(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 4, apArg3);
}
}   // namespace ns_hkOArchive_writeArray32u

// @f4 0x1417c5bc0
namespace ns_hkOArchive_writeArray64 {
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArray64(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 8, apArg3);
}
}   // namespace ns_hkOArchive_writeArray64

// @f4 0x1417c5be0
namespace ns_hkOArchive_writeArray64u {
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArray64u(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 8, apArg3);
}
}   // namespace ns_hkOArchive_writeArray64u

// @f4 0x1417c5c00
namespace ns_hkOArchive_writeArrayFloat32_float_int {
void hkOArchive_writeArrayGeneric(void*, void*, int, int);

void hkOArchive_writeArrayFloat32(void* apArg1, void* apArg2, int apArg3)
{
    hkOArchive_writeArrayGeneric(apArg1, apArg2, 4, apArg3);
}
}   // namespace ns_hkOArchive_writeArrayFloat32_float_int

// @f4 0x1417c5c20
namespace ns_hkOArchive_writeArrayFloat32_double_int {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    long m_refAndSize;
};

class hkStreamWriter;

class hkOArchive : public hkReferencedObject
{
public:
    void hkOArchive_writeFloat32(float f);
    void writeArrayFloat32(const double* array, int nelem);
    hkStreamWriter* m_writer;   // 0x10
    char m_byteSwap;            // 0x18
};

// src: PC_PDB_2019 0x1417c5c20
void hkOArchive::writeArrayFloat32(const double* array, int nelem)
{
    for (int i = 0; i < nelem; i++)
        hkOArchive_writeFloat32((float)array[i]);
}
}   // namespace ns_hkOArchive_writeArrayFloat32_double_int

// @f4 0x1417c5ca0
namespace ns_hkOArchive_writeArrayGeneric {
class hkOArchive : public hkReferencedObject
{
public:
    void writeArrayGeneric(const void* ptr, int elemSize, int arraySize);
    hkRefPtr<hkStreamWriter> m_writer;
    hkBool m_byteSwap;
};

// Byte copy with an int count; the game calls it at this address, which the symbol map does not tie to hkString::memCpy.
void hkString_memCpy(void* dst, const void* src, int nbytes);

// src: PC_PDB_2019 0x1417c5ca0
void hkOArchive::writeArrayGeneric(const void* ptr, int elemSize, int arraySize)
{
    if (!m_byteSwap)
    {
        m_writer->write(ptr, elemSize * arraySize);
    }
    else
    {
        hkUint8 buf[512]; // Scratch buffer for byte-swapped output.
        const hkUint8* source = static_cast<const hkUint8*>(ptr);
        int remaining = elemSize * arraySize;
        const int capacity = sizeof(buf);
        int bytes = capacity;
        int elements = bytes / elemSize;
        const int tail = remaining % capacity;
        const int tailElements = tail / elemSize;

        while (remaining > 0)
        {
            if (remaining < capacity)
            {
                bytes = tail;
                elements = tailElements;
            }

            hkString_memCpy(buf, source, bytes);
            switch (elemSize)
            {
            case 2:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[1]);
                    element += 2;
                }
                break;
            }
            case 4:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[3]);
                    std::swap(element[1], element[2]);
                    element += 4;
                }
                break;
            }
            case 8:
            {
                hkUint8* element = buf;
                for (int i = 0; i < elements; ++i)
                {
                    std::swap(element[0], element[7]);
                    std::swap(element[1], element[6]);
                    std::swap(element[2], element[5]);
                    std::swap(element[3], element[4]);
                    element += 8;
                }
                break;
            }
            }
            m_writer->write(buf, bytes);
            source += bytes;
            remaining -= bytes;
        }
    }
}
}   // namespace ns_hkOArchive_writeArrayGeneric

// @f4 0x1417c5ea0
namespace ns_hkOArchive_writeRaw {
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


void hkOArchive_writeRaw(Object* apArg1)
{
    apArg1->m10->vf5();
}
}   // namespace ns_hkOArchive_writeRaw

// @f4 0x1417c5ec0
namespace ns_hkOArchive_setByteSwap {
// src: PC_PDB_2019 0x1417c5ec0  hkOArchive::setByteSwap
struct hkOArchive
{
    uint8_t pad0[0x18];       // 0x00
    uint8_t byteSwap;         // 0x18
    void setByteSwap(int on);
};

void hkOArchive::setByteSwap(int on)
{
    byteSwap = (uint8_t)on;
}
}   // namespace ns_hkOArchive_setByteSwap

// @f4 0x1417c5ed0
namespace ns_hkOArchive_getByteSwap {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkOArchive_getByteSwap(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m18;
    return apArg2;
}
}   // namespace ns_hkOArchive_getByteSwap

// @f4 0x1417c5ee0
namespace ns_hkOArchive_isOk {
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
    virtual void vf4(void*);
};


void* hkOArchive_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace ns_hkOArchive_isOk

// @f4 0x1417c5f10
namespace ns_hkOArchive_getStreamWriter {
// hkOArchive_getStreamWriter: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkOArchive_getStreamWriter(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkOArchive_getStreamWriter

// @f4 0x1417c5f20
namespace ns_hkOArchive_setStreamWriter {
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

class hkStreamWriter : public hkReferencedObject
{
};

class hkOArchive : public hkReferencedObject
{
public:
    void setStreamWriter(hkStreamWriter* newWriter);


    hkRefPtr<hkStreamWriter> m_writer;
};

// src: PC_PDB_2019 0x1417c5f20
void hkOArchive::setStreamWriter(hkStreamWriter* newWriter)
{
    m_writer = newWriter;
}
}   // namespace ns_hkOArchive_setStreamWriter

// @f4 0x1417c5fc0
namespace ns_hkOArchive_operator_delete {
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

void hkOArchive_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkOArchive_operator_delete

// @f4 0x1417c6010
namespace ns_hkOArchive_scalar_deleting_dtor {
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

extern void hkOArchive_dtor(hkReferencedObject* self);

void* hkOArchive_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkOArchive_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkOArchive_scalar_deleting_dtor
