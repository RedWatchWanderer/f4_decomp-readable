// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdAdfReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea280
namespace ns_finishLoadedObjecthkcdAdf {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdAdf() {
}
}   // namespace ns_finishLoadedObjecthkcdAdf

// @f4 0x141dea290
namespace ns_cleanupLoadedObjecthkcdAdf {
void hkcdAdf_dtor();

void cleanupLoadedObjecthkcdAdf(void)
{
    hkcdAdf_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkcdAdf

// @f4 0x141dea2a0
namespace ns_hkcdAdf_ctor {
// src: PC_PDB_2019 0x141dea2a0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkcdAdf {
public:
    hkcdAdf(class hkFinishLoadedObjectFlag);
};

hkcdAdf::hkcdAdf(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkcdAdf_ctor

// @f4 0x141dea350
namespace ns_hkcdAdf_operator_delete {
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

struct hkcdAdf {
    static void operator delete(void* p, size_t nbytes);
    uint8_t m_data[0x80];
};
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    uint16_t m_referenceCount;    // 08
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t m_pad;
};

// src: PC_PDB_2019 0x141dea350 (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR delete)
void hkcdAdf::operator delete(void* p, size_t) {
    if (p)
        hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkcdAdf));
}
}   // namespace ns_hkcdAdf_operator_delete

// @f4 0x141dea390
namespace ns_hkcdAdf_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdAdf_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkcdAdf_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x80);
    }
    return self;
}
}   // namespace ns_hkcdAdf_scalar_deleting_dtor

// @f4 0x142b022b0
namespace ns_init_hkcdAdfClass {
extern unsigned char hkcdAdfClass_Members[];
extern unsigned char hkcdAdfClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdAdfClass()
{
    hkClass_ctor(hkcdAdfClass, "hkcdAdf", 0, 128, 0, 0, 0, 0, hkcdAdfClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdAdfClass
