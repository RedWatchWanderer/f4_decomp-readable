// Functions of Havok/common/geometryutilities/mesh/memory/hkMemoryMeshVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>

// @f4 0x141f5e0b0
namespace ns_hkMemoryMeshVertexBuffer_calculateElementOffsets {
typedef unsigned char hkUint8;

struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_NONE = 0,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_UINT8_DWORD,
        TYPE_ARGB32,
        TYPE_FLOAT16,
        TYPE_FLOAT32,
        TYPE_VECTOR4,
        TYPE_LAST
    };

    struct Element
    {
        hkUint8 m_dataType;
        hkUint8 m_numValues;
        hkUint8 m_usage;
        hkUint8 m_subUsage;
        hkUint8 m_flags;
        hkUint8 m_pad[3];
    };

    enum { MAX_ELEMENTS = 32 };

    Element m_elements[MAX_ELEMENTS];
    int m_numElements;
};

// Size in bytes of one value of each component type.
extern const hkUint8 hkVertexFormat_s_dataTypeToSize[];

class hkMemoryMeshVertexBuffer
{
public:
    static int calculateElementOffsets(const hkVertexFormat& format, int offsets[]);
};

// src: PC_PDB_2019 0x141f5e0b0
int hkMemoryMeshVertexBuffer::calculateElementOffsets(const hkVertexFormat& format, int offsets[])
{
    const int numElements = format.m_numElements;
    int offset = 0;
    int maxAlign = 4;

    // Vector4 elements go first so they stay 16-byte aligned
    for (int i = 0; i < numElements; i++)
    {
        const hkVertexFormat::Element& ele = format.m_elements[i];
        if (ele.m_dataType == hkVertexFormat::TYPE_VECTOR4)
        {
            offsets[i] = offset;
            maxAlign = 16;
            offset += 16 * ele.m_numValues;
        }
    }

    for (int i = 0; i < numElements; i++)
    {
        const hkVertexFormat::Element& ele = format.m_elements[i];
        if (ele.m_dataType != hkVertexFormat::TYPE_VECTOR4)
        {
            offsets[i] = offset;
            int size;
            if (ele.m_dataType == hkVertexFormat::TYPE_ARGB32)
            {
                size = 4;
            }
            else
            {
                size = hkVertexFormat_s_dataTypeToSize[ele.m_dataType] * ele.m_numValues;
            }
            offset = (offset + size + 3) & ~3;
        }
    }

    return (offset + maxAlign - 1) & ~(maxAlign - 1);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_calculateElementOffsets

// @f4 0x141f5e170
namespace ns_hkMemoryMeshVertexBuffer_calculateElementOffset {
extern const unsigned char hkVertexFormat_s_dataTypeToSize[];
struct hkVertexFormat
{
    struct Element
    {
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned char m_usage;
        unsigned char m_subUsage;
        unsigned char unk04[4];
    };
    Element m_elements[32];
    int m_numElements;
};
class hkMemoryMeshVertexBuffer
{
public:
    static int calculateElementOffset(const hkVertexFormat& format, unsigned char usage, int subUsage);
};
// src: PC_PDB_2019 0x141f5e170
int hkMemoryMeshVertexBuffer::calculateElementOffset(const hkVertexFormat& format, unsigned char usage, int subUsage)
{
    int offset = 0;
    int n = format.m_numElements;
    for (int i = 0; i < n; i++)
    {
        const hkVertexFormat::Element& e = format.m_elements[i];
        if (e.m_usage == usage && e.m_subUsage == subUsage)
            return offset;
        if (e.m_dataType == 0xb)
            offset += e.m_numValues << 4;
    }
    for (int i = 0; i < n; i++)
    {
        const hkVertexFormat::Element& e = format.m_elements[i];
        if (e.m_usage == usage && e.m_subUsage == subUsage)
            return offset;
        int size;
        if (e.m_dataType == 0xb)
            continue;
        if (e.m_dataType == 8)
            size = 4;
        else
            size = hkVertexFormat_s_dataTypeToSize[e.m_dataType] * e.m_numValues;
        offset = (offset + size + 3) & ~3;
    }
    return -1;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_calculateElementOffset

// @f4 0x141f5e250
namespace ns_hkMemoryMeshVertexBuffer_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x1ac];
    unsigned char m1b4; // +0x1b4
};

extern unsigned char hkMemoryMeshVertexBuffer_vftable[];
void hkMemoryMeshVertexBuffer_handleEndian(Object*, int);

void* hkMemoryMeshVertexBuffer_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkMemoryMeshVertexBuffer_vftable;
    if (apArg2 != 0)
    {
        if (apArg1->m1b4 != 0)
        {
            hkMemoryMeshVertexBuffer_handleEndian(apArg1, apArg2);
        }
    }
    return apArg1;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f5e290
namespace ns_hkMemoryMeshVertexBuffer_handleEndian {
// src: PC_PDB_2019 0x141f5e290
// Havok/Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshVertexBuffer.cpp

class hkVertexFormat
{
public:
    enum ComponentType
    {
        TYPE_NONE = 0,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_UINT8_DWORD,
        TYPE_ARGB32,
        TYPE_FLOAT16,
        TYPE_FLOAT32,
        TYPE_VECTOR4,
        TYPE_LAST
    };

    enum { MAX_ELEMENTS = 32 };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkUint8 m_usage;
        hkUint8 m_subUsage;
        hkUint8 m_flags;
        hkUint8 m_pad[3];
    };

    Element m_elements[MAX_ELEMENTS];
    int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
};

class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    void handleEndian();

    hkVertexFormat m_format;
    int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];
    hkArray<hkUint8> m_memory;
    int m_vertexStride;
    hkBool m_locked;
    int m_numVertices;
    hkBool m_isBigEndian;
    hkBool m_isSharable;
};

void hkMemoryMeshVertexBuffer::handleEndian()
{
    hkUint8* vertex = m_memory.begin();
    for (int i = 0; i < m_numVertices; i++)
    {
        for (int j = 0; j < m_format.m_numElements; j++)
        {
            hkUint8* data = vertex + m_elementOffsets[j];

            for (int k = 0; k < m_format.m_elements[j].m_numValues; k++)
            {
                switch (m_format.m_elements[j].m_dataType)
                {
                    case hkVertexFormat::TYPE_INT16:
                    case hkVertexFormat::TYPE_UINT16:
                    case hkVertexFormat::TYPE_FLOAT16:
                        {
                            hkMath::swap(data[0], data[1]);
                            data += 2;
                            break;
                        }
                    case hkVertexFormat::TYPE_INT32:
                    case hkVertexFormat::TYPE_UINT32:
                    case hkVertexFormat::TYPE_UINT8_DWORD:
                    case hkVertexFormat::TYPE_ARGB32:
                    case hkVertexFormat::TYPE_FLOAT32:
                        {
                            hkMath::swap(data[0], data[3]);
                            hkMath::swap(data[1], data[2]);
                            data += 4;
                            break;
                        }
                    case hkVertexFormat::TYPE_VECTOR4:
                        {
                            hk_size_t n = 4;
                            do
                            {
                                hkMath::swap(data[0], data[3]);
                                hkMath::swap(data[1], data[2]);
                                data += 4;
                            } while (--n);
                            break;
                        }
                    default:
                        break;
                }
            }
        }
        vertex += m_vertexStride;
    }
}
}   // namespace ns_hkMemoryMeshVertexBuffer_handleEndian

// @f4 0x141f5e440
namespace ns_hkMemoryMeshVertexBuffer_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkMemoryMeshVertexBuffer_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkMemoryMeshVertexBuffer_operator_new

// @f4 0x141f5e470
namespace ns_hkMemoryMeshVertexBuffer_operator_delete {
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

void hkMemoryMeshVertexBuffer_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_operator_delete

// @f4 0x141f5e4c0
namespace ns_hkMeshVertexBuffer_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    // The calling thread's router lives in a thread-local slot.
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }

    void* m_stack;               // 0x00
    void* m_stackEnd;            // 0x08
    void* m_unk10;               // 0x10
    void* m_unk18;               // 0x18
    void* m_unk20;               // 0x20
    void* m_unk28;               // 0x28
    void* m_unk30;               // 0x30
    void* m_unk38;               // 0x38
    void* m_unk40;               // 0x40
    void* m_unk48;               // 0x48
    void* m_temp;                // 0x50
    hkMemoryAllocator* m_heap;   // 0x58
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    // Allocated size in the upper half; 0xffff when the object was not sized at allocation.
    uint16_t getMemorySize() const { return m_memSize; }

    uint16_t m_refCount;   // 0x08
    uint16_t m_memSize;    // 0x0A
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// Frees the object on the thread's heap, using its recorded size when it has one.
// src: PC_PDB_2019 0x141f5e4c0
void hkMeshVertexBuffer::operator delete(void* p, unsigned __int64 nbytes)
{
    hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
    int size = static_cast<int>(nbytes);
    if (object->getMemorySize() != 0xffff)
        size = object->getMemorySize();
    hkMemoryRouter::getInstance().heap().blockFree(p, size);
}
}   // namespace ns_hkMeshVertexBuffer_operator_delete

// @f4 0x141f5e520
namespace ns_hkMemoryMeshVertexBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryMeshVertexBuffer_dtor(void* self);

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
    hkMemoryMeshVertexBuffer_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x1b8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_scalar_deleting_dtor

// @f4 0x141f5e580
namespace ns_hkMeshVertexBuffer_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMeshVertexBuffer_scalar_deleting_dtor

// @f4 0x141f5e610
namespace ns_hkMemoryMeshVertexBuffer_getNumVertices {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    unsigned __int64 unkd8;
    unsigned __int64 unke0;
    unsigned __int64 unke8;
    unsigned __int64 unkf0;
    unsigned __int64 unkf8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1a0;
    unsigned __int64 unk1a8;
    int value;
};
int hkMemoryMeshVertexBuffer_getNumVertices(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkMemoryMeshVertexBuffer_getNumVertices

// @f4 0x141f5e620
namespace ns_hkMemoryMeshVertexBuffer_getVertexFormat {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkVertexFormat_operator_assign(void*, void*);

void hkMemoryMeshVertexBuffer_getVertexFormat(Object* apArg1, void* apArg2)
{
    hkVertexFormat_operator_assign(apArg2, &apArg1->m10);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_getVertexFormat

// @f4 0x141f5e630
namespace ns_hkMemoryMeshVertexBuffer_isSharable {
struct Object;

struct Object
{
    uint8_t pad0[0x1b5];
    unsigned char m1b5; // +0x1b5
};


bool hkMemoryMeshVertexBuffer_isSharable(Object* apArg1)
{
    return (apArg1->m1b5 != 0);
}
}   // namespace ns_hkMemoryMeshVertexBuffer_isSharable
