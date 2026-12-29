// Functions of Havok/behavior/behavior/classes/reflections/hkbMessageLogReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include "havok_base.h"

// @f4 0x141de9880
namespace ns_finishLoadedObjecthkbMessageLog {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbMessageLog() {
}
}   // namespace ns_finishLoadedObjecthkbMessageLog

// @f4 0x141de9890
namespace ns_cleanupLoadedObjecthkbMessageLog {
void hkbMessageLog_dtor();

void cleanupLoadedObjecthkbMessageLog(void)
{
    hkbMessageLog_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkbMessageLog

// @f4 0x141de98a0
namespace ns_hkbMessageLog_ctor_hkFinishLoadedObjectFlag {
struct Obj
{
    void* hkbMessageLog_ctor_hkFinishLoadedObjectFlag();
};

void* Obj::hkbMessageLog_ctor_hkFinishLoadedObjectFlag()
{
    return this;
}
}   // namespace ns_hkbMessageLog_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de98b0
namespace ns_hkbMessageLog_operator_new {
// src: PC_PDB_2019 0x141de98b0
class hkbMessageLog {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbMessageLog::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbMessageLog_operator_new

// @f4 0x141de98c0
namespace ns_hkbMessageLog_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkbMessageLog_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkbMessageLog_operator_delete

// @f4 0x141de9900
namespace ns_hkbMessageLog_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbMessageLog_dtor(void* self);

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
    hkbMessageLog_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkbMessageLog_scalar_deleting_dtor

// @f4 0x142b018f0
namespace ns_init_hkbMessageLogClass {
extern unsigned char hkbMessageLog_Members[];
extern unsigned char hkbMessageLogClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbMessageLogClass()
{
    hkClass_ctor(hkbMessageLogClass, "hkbMessageLog", 0, 16, 0, 0, 0, 0, hkbMessageLog_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbMessageLogClass
