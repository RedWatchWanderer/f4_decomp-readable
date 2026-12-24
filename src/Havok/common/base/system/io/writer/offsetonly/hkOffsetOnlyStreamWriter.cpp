// Functions of Havok/common/base/system/io/writer/offsetonly/hkOffsetOnlyStreamWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419347d0
namespace ns_hkOffsetOnlyStreamWriter_ctor {
// src: PC_PDB_2019 0x1419347d0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkStreamWriter
{
public:
    hkStreamWriter() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkStreamWriter();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
public:
    hkOffsetOnlyStreamWriter();

    int m_offset;   // 10
    int m_eofOffset;   // 14
};

hkOffsetOnlyStreamWriter::hkOffsetOnlyStreamWriter()
    : m_offset(0), m_eofOffset(0)
{
}
}   // namespace ns_hkOffsetOnlyStreamWriter_ctor

// @f4 0x141934800
namespace ns_hkOffsetOnlyStreamWriter_isOk {
unsigned char* hkOffsetOnlyStreamWriter_isOk(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hkOffsetOnlyStreamWriter_isOk

// @f4 0x141934810
namespace ns_hkOffsetOnlyStreamWriter_write {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkStreamWriter
{
public:
    virtual void unknown000();
    uint8_t unknown008[8];
};

class hkOffsetOnlyStreamWriter : public hkStreamWriter
{
public:
    int m_offset;
    int m_eofOffset;

    virtual int write(const void* source, int count);
};

int hkOffsetOnlyStreamWriter_write(hkOffsetOnlyStreamWriter* const object, const void* source, int count)
{
    int eofOffset = object->m_eofOffset;
    object->m_offset += count;
    if (object->m_offset > eofOffset)
        eofOffset = object->m_offset;
    object->m_eofOffset = eofOffset;
    return count;
}
}   // namespace ns_hkOffsetOnlyStreamWriter_write

// @f4 0x141934830
namespace ns_hkOffsetOnlyStreamWriter_seekTellSupported {
unsigned char* hkOffsetOnlyStreamWriter_seekTellSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hkOffsetOnlyStreamWriter_seekTellSupported

// @f4 0x141934840
namespace ns_hkOffsetOnlyStreamWriter_seek {
struct Gauge
{
    uint64_t unk00;
    uint64_t unk08;
    int32_t current;
    int32_t maximum;
};

int32_t* hkOffsetOnlyStreamWriter_seek(Gauge* gauge, int32_t* out, int32_t value, uint32_t mode)
{
    switch (mode)
    {
    case 0:
        gauge->current = value;
        break;
    case 1:
        gauge->current += value;
        break;
    case 2:
        gauge->current = gauge->maximum - value;
        break;
    }
    int32_t max = gauge->maximum;
    *out = 0;
    if (gauge->current > max)
        max = gauge->current;
    gauge->maximum = max;
    return out;
}
}   // namespace ns_hkOffsetOnlyStreamWriter_seek

// @f4 0x141934890
namespace ns_hkOffsetOnlyStreamWriter_tell {
// src: PC_PDB_2019 0x141934890  virtual int hkOffsetOnlyStreamWriter::tell() const
struct hkOffsetOnlyStreamWriter_tell
{
    uint8_t pad0[0x10];   // 0x00
    int value;                // 0x10
    int get() const;
};

int hkOffsetOnlyStreamWriter_tell::get() const
{
    return value;
}
}   // namespace ns_hkOffsetOnlyStreamWriter_tell

// @f4 0x1419348a0
namespace ns_hkOffsetOnlyStreamWriter_operator_delete {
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

void hkOffsetOnlyStreamWriter_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkOffsetOnlyStreamWriter_operator_delete

// @f4 0x1419348f0
namespace ns_hkOffsetOnlyStreamWriter_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkOffsetOnlyStreamWriter_scalar_deleting_dtor
