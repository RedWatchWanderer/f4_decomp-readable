// Functions of Havok/common/base/system/io/reader/memory/hkMemoryStreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "fields/hkMemoryStreamReader.h"

// @f4 0x141935880  Havok/common/base/system/io/reader/memory/hkMemoryStreamReader.cpp:29
namespace ns_hkMemoryStreamReader_dtor {
struct hkMemoryRouter
{
    char pad0[0x58];
    void* m_heap; // +0x58
};

extern const void* const hkMemoryStreamReader_vftable[];
extern const void* const hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* (__stdcall* imp_TlsGetValue)(uint32_t);

struct hkMemoryStreamReader
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t m_buf;
    uint64_t unk18;
    uint32_t m_memType;
};

void hkMemoryRouter_easyFree(void* threadData, void* buffer);

void hkMemoryStreamReader_dtor(hkMemoryStreamReader* reader)
{
    reader->vtable = hkMemoryStreamReader_vftable;

    if (reader->m_memType <= 1)
    {
        void* buffer = (void*)reader->m_buf;
        void* tls = imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter_easyFree(reinterpret_cast<hkMemoryRouter*>(tls)->m_heap, buffer);
    }

    reader->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkMemoryStreamReader_dtor

// @f4 0x1419358f0  Havok/common/base/system/io/reader/memory/hkMemoryStreamReader.cpp:37
extern void hkString_memCpy(uint64_t, uint64_t, uint32_t);

int hkMemoryStreamReader_read(int64_t self,uint64_t buf,int nbytes)
{
  int bufCurrent = ((fields::hkMemoryStreamReader *)self)->m_bufSize - ((fields::hkMemoryStreamReader *)self)->m_bufCurrent;
  int result = nbytes;
  if (bufCurrent < nbytes) {
    result = bufCurrent;
  }
  hkString_memCpy(buf, (uint64_t)((int64_t)((fields::hkMemoryStreamReader *)self)->m_bufCurrent + *(int64_t *)&((fields::hkMemoryStreamReader *)self)->m_buf), (uint32_t)(result));
  ((fields::hkMemoryStreamReader *)self)->m_bufCurrent += result;
  if ((result == 0) && (nbytes != 0)) {
    *(uint8_t *)&((fields::hkMemoryStreamReader *)self)->m_hitEof_m_bool = 1;
  }
  return result;
}

// @f4 0x141935960  Havok/common/base/system/io/reader/memory/hkMemoryStreamReader.cpp:49
// src: PC_PDB_2019 0x141935960
struct Buffer
{
    char m_gap0[0x18];
    int m_bufCurrent;
    int m_bufSize;
    int m_gap1;
    unsigned char m_hitEof;
};

int hkMemoryStreamReader_skip(Buffer* b, int n)
{
    int pos = b->m_bufCurrent;
    int space = b->m_bufSize - pos;
    int take = space < n ? space : n;
    b->m_bufCurrent += take;
    if (take == 0 && n != 0) b->m_hitEof = 1;
    return take;
}

// @f4 0x141935990  Havok/common/base/system/io/reader/memory/hkMemoryStreamReader.cpp:60
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x24];
    unsigned char m_hitEof; // +0x24
};

struct Object2
{
    unsigned char m_bool; // +0x0
};


Object2* hkMemoryStreamReader_isOk(Object* apArg1, Object2* apArg2)
{
    apArg2->m_bool = (apArg1->m_hitEof == 0);
    return apArg2;
}

// @f4 0x1419359b0  Havok/common/base/system/io/reader/memory/hkMemoryStreamReader.cpp:65
struct Stream
{
    uint64_t unk00;
    uint64_t unk08;
    const uint8_t* m_buf;
    int32_t m_bufCurrent;
    int32_t m_bufSize;
};

void hkMemUtil_memCpy(void* destination, const void* source, int32_t count);

int32_t hkMemoryStreamReader_peek(Stream* stream, void* destination, int32_t requested)
{
    int32_t position = stream->m_bufCurrent;
    int32_t count = requested;
    int32_t remaining = stream->m_bufSize - position;
    if (remaining < count)
        count = remaining;
    hkMemUtil_memCpy(destination, stream->m_buf + position, count);
    return count;
}

// @f4 0x1419359f0  Havok/common/base/system/io/reader/memory/hkMemoryStreamReader.cpp:72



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
	int m_bufCurrent;      // 18
	int m_bufSize;      // 1C
	int m_memType;          // 20
	hkBool m_hitEof;     // 24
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
		absOffset = m_bufCurrent + relOffset;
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
	m_bufCurrent = absOffset;
	m_hitEof = false;
	return result;
}

// @f4 0x141935a60  Havok/common/base/system/io/reader/memory/hkMemoryStreamReader.cpp:103
// src: PC_PDB_2019 0x141935a60  virtual int hkMemoryStreamReader::tell() const
struct hkMemoryStreamReader_tell
{
    uint8_t pad0[0x18];   // 0x00
    int m_bufCurrent;                // 0x18
    int get() const;
};

int hkMemoryStreamReader_tell::get() const
{
    return m_bufCurrent;
}

// @f4 0x141935a70  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:856
int hkMath_min2_int_int_hkMemoryStreamReader(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}

// @f4 0x141935a80  Havok/common/base/system/io/reader/memory/hkMemoryStreamReader.h:17
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkMemoryStreamReader_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->blockFree(object, (unsigned int)index);
}

// @f4 0x141935ad0
namespace ns_hkMemoryStreamReader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryStreamReader_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkMemoryStreamReader_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->blockFree(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkMemoryStreamReader_scalar_deleting_dtor
