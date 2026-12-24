// Functions of Havok/common/base/system/io/reader/memory/hkMemoryStreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x141935880
namespace ns_hkMemoryStreamReader_dtor {
extern const void* const hkMemoryStreamReader_vftable[];
extern const void* const hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall* imp_TlsGetValue)(uint32_t);

struct Object
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

void hkMemoryRouter_easyFree(void* threadData, void* buffer);

void hkMemoryStreamReader_dtor(Object* reader)
{
    reader->vtable = hkMemoryStreamReader_vftable;

    if (reader->unk20 <= 1)
    {
        void* buffer = (void*)reader->unk10;
        void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter_easyFree(*(void**)((char*)tls + 0x58), buffer);
    }

    reader->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkMemoryStreamReader_dtor

// @f4 0x1419358f0
namespace ns_hkMemoryStreamReader_read {
extern void hkString_memCpy(uint64_t, uint64_t, uint32_t);

int hkMemoryStreamReader_read(int64_t argument1,uint64_t argument2,int argument3)
{
  int value1;
  int value2;

  value1 = *(int *)(argument1 + 0x1c) - *(int *)(argument1 + 0x18);
  value2 = argument3;
  if (value1 < argument3) {
    value2 = value1;
  }
  hkString_memCpy((uint64_t)(argument2), (uint64_t)((int64_t)*(int *)(argument1 + 0x18) + *(int64_t *)(argument1 + 0x10)), (uint32_t)(value2));
  *(int *)(argument1 + 0x18) = *(int *)(argument1 + 0x18) + value2;
  if ((value2 == 0) && (argument3 != 0)) {
    *(uint8_t *)(argument1 + 0x24) = 1;
  }
  return value2;
}
}   // namespace ns_hkMemoryStreamReader_read

// @f4 0x141935960
namespace ns_hkMemoryStreamReader_skip {
// src: PC_PDB_2019 0x141935960
struct Buffer
{
    char m_gap0[0x18];
    int m_pos;
    int m_end;
    int m_gap1;
    unsigned char m_flag;
};

int hkMemoryStreamReader_skip(Buffer* b, int n)
{
    int pos = b->m_pos;
    int space = b->m_end - pos;
    int take = space < n ? space : n;
    b->m_pos += take;
    if (take == 0 && n != 0) b->m_flag = 1;
    return take;
}
}   // namespace ns_hkMemoryStreamReader_skip

// @f4 0x141935990
namespace ns_hkMemoryStreamReader_isOk {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x24];
    unsigned char m24; // +0x24
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkMemoryStreamReader_isOk(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m24 == 0);
    return apArg2;
}
}   // namespace ns_hkMemoryStreamReader_isOk

// @f4 0x1419359b0
namespace ns_hkMemoryStreamReader_peek {
struct Stream
{
    uint64_t unk00;
    uint64_t unk08;
    const uint8_t* data;
    int32_t position;
    int32_t size;
};

void hkMemUtil_memCpy_void_void_int(void* destination, const void* source, int32_t count);

int32_t hkMemoryStreamReader_peek(Stream* stream, void* destination, int32_t requested)
{
    int32_t position = stream->position;
    int32_t count = requested;
    int32_t remaining = stream->size - position;
    if (remaining < count)
        count = remaining;
    hkMemUtil_memCpy_void_void_int(destination, stream->data + position, count);
    return count;
}
}   // namespace ns_hkMemoryStreamReader_peek

// @f4 0x1419359f0
namespace ns_hkMemoryStreamReader_seek {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
	hkResult(hkResultEnum b) : m_enum(b) {}
	hkResultEnum m_enum;
};

struct hkBool
{
	hkBool& operator=(bool b) { m_bool = static_cast<char>(b); return *this; }
	char m_bool;
};

class hkSeekableStreamReader
{
public:
	enum SeekWhence { STREAM_SET = 0, STREAM_CUR = 1, STREAM_END = 2 };
	virtual hkResult seek(int relOffset, SeekWhence whence) = 0;
	uint64_t unk08;  // 08
};

class hkMemoryStreamReader : public hkSeekableStreamReader
{
public:
	virtual hkResult seek(int relOffset, SeekWhence whence);

	const char* m_buf;  // 10
	int m_current;      // 18
	int m_bufSize;      // 1C
	int unk20;          // 20
	hkBool m_isEof;     // 24
};

// src: PC_PDB_2019 0x1419359f0
hkResult hkMemoryStreamReader::seek(int relOffset, SeekWhence whence)
{
	int absOffset = -1;
	switch (whence) {
	case STREAM_SET:
		absOffset = relOffset;
		break;
	case STREAM_CUR:
		absOffset = m_current + relOffset;
		break;
	case STREAM_END:
		absOffset = m_bufSize - relOffset;
		break;
	}
	hkResult result = HK_SUCCESS;
	if (absOffset < 0) {
		absOffset = 0;
		result = HK_FAILURE;
	} else if (absOffset > m_bufSize) {
		absOffset = m_bufSize;
		result = HK_FAILURE;
	}
	m_current = absOffset;
	m_isEof = false;
	return result;
}
}   // namespace ns_hkMemoryStreamReader_seek

// @f4 0x141935a60
namespace ns_hkMemoryStreamReader_tell {
// src: PC_PDB_2019 0x141935a60  virtual int hkMemoryStreamReader::tell() const
struct hkMemoryStreamReader_tell
{
    uint8_t pad0[0x18];   // 0x00
    int value;                // 0x18
    int get() const;
};

int hkMemoryStreamReader_tell::get() const
{
    return value;
}
}   // namespace ns_hkMemoryStreamReader_tell

// @f4 0x141935a70
namespace ns_hkMath_min2_int_int_hkMemoryStreamReader {
int hkMath_min2_int_int_hkMemoryStreamReader(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_min2_int_int_hkMemoryStreamReader

// @f4 0x141935a80
namespace ns_hkMemoryStreamReader_operator_delete {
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

void hkMemoryStreamReader_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMemoryStreamReader_operator_delete

// @f4 0x141935ad0
namespace ns_hkMemoryStreamReader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryStreamReader_dtor(void* self);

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
    hkMemoryStreamReader_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryStreamReader_scalar_deleting_dtor
