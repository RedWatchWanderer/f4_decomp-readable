// Functions of Havok/common/base/system/io/reader/memory/hkMemoryStreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419357e0
namespace ns_hkMemoryStreamReader_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: Havok (HK_THREAD_LOCAL on Windows: a TLS slot read with TlsGetValue)
template <class T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(__int64)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

class hkMemoryAllocator;

// src: PC_PDB_2019 (hkMemoryRouter, reduced: heap allocator at +0x58)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }
    static void* easyAlloc(hkMemoryAllocator& b, int nbytes);


    char m_unk00[0x58];   // stack, temp and solver allocators
    hkMemoryAllocator* m_heap;   // 58
};

// hkMemoryRouter::s_memoryRouter
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

inline hkMemoryRouter& hkMemoryRouter::getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }

// hkString::memCpy (the shared map binds its address under the folded name hkString::memSet)
void hkString_memCpy(void* dst, const void* src, int nbytes);

// src: Havok (hkReferencedObject: reference count 1, memory size 0xffff = not heap-sized)
class hkReferencedObject
{
public:
    hkReferencedObject() : m_referenceCount(1), m_memSizeAndFlags(0xffff) {}
    virtual ~hkReferencedObject() {}

    short m_referenceCount;             // 08
    unsigned short m_memSizeAndFlags;   // 0a
};

class hkStreamReader : public hkReferencedObject
{
};

class hkSeekableStreamReader : public hkStreamReader
{
};

// src: Havok (hkBool: a bool stored as a char)
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

// src: PC_PDB_2019 0x1419357e0
class hkMemoryStreamReader : public hkSeekableStreamReader
{
public:
    enum MemoryType
    {
        MEMORY_COPY = 0,
        MEMORY_TAKE = 1,
        MEMORY_INPLACE = 2
    };

    hkMemoryStreamReader(const void* mem, int memSize, MemoryType mt);

    char* m_buf;            // 10
    int m_bufCurrent;       // 18
    int m_bufSize;          // 1c
    MemoryType m_memType;   // 20
    hkBool m_hitEof;        // 24
};

hkMemoryStreamReader::hkMemoryStreamReader(const void* mem, int memSize, MemoryType mt)
    : m_bufCurrent(0), m_bufSize(memSize), m_memType(mt), m_hitEof(false)
{
    if (m_memType == MEMORY_COPY)
    {
        m_buf = static_cast<char*>(hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(), memSize));
        hkString_memCpy(m_buf, mem, memSize);
    }
    else
    {
        m_buf = static_cast<char*>(const_cast<void*>(mem));
    }
}
}   // namespace ns_hkMemoryStreamReader_ctor
