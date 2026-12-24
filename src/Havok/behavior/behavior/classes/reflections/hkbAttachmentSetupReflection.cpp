// Functions of Havok/behavior/behavior/classes/reflections/hkbAttachmentSetupReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddfba0
namespace ns_finishLoadedObjecthkbAttachmentSetup {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbAttachmentSetup_vftable;

void finishLoadedObjecthkbAttachmentSetup(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbAttachmentSetup_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbAttachmentSetup

// @f4 0x141ddfbc0
namespace ns_cleanupLoadedObjecthkbAttachmentSetup {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAttachmentSetup(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAttachmentSetup

// @f4 0x141ddfbd0
namespace ns_getVtablehkbAttachmentSetup {
extern unsigned char hkbAttachmentSetup_vftable[];

void* getVtablehkbAttachmentSetup()
{
    return hkbAttachmentSetup_vftable;
}
}   // namespace ns_getVtablehkbAttachmentSetup

// @f4 0x141ddfbe0
namespace ns_hkEnum_hkbAttachmentSetup_AttachmentType_signed_char_ctor {
// src: PC_PDB_2019 0x141ddfbe0
struct hkEnum_hkbAttachmentSetup_AttachmentType_signed_char_ctor
{
    hkEnum_hkbAttachmentSetup_AttachmentType_signed_char_ctor();
};

hkEnum_hkbAttachmentSetup_AttachmentType_signed_char_ctor::hkEnum_hkbAttachmentSetup_AttachmentType_signed_char_ctor()
{
}
}   // namespace ns_hkEnum_hkbAttachmentSetup_AttachmentType_signed_char_ctor

// @f4 0x141ddfbf0
namespace ns_hkbAttachmentSetup_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbAttachmentSetup_vftable[];

Object* hkbAttachmentSetup_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbAttachmentSetup_vftable;
    return apArg1;
}
}   // namespace ns_hkbAttachmentSetup_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ddfc00
namespace ns_hkbAttachmentSetup_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbAttachmentSetup_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbAttachmentSetup_dtor

// @f4 0x141ddfc10
namespace ns_hkbAttachmentSetup_operator_new_hkbAttachmentSetupReflection {
// src: PC_PDB_2019 0x141ddfc10  static void* hkbAttachmentSetup::operator new(unsigned __int64, void* p)
void* hkbAttachmentSetup_operator_new_hkbAttachmentSetupReflection(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbAttachmentSetup_operator_new_hkbAttachmentSetupReflection

// @f4 0x141ddfc20
namespace ns_hkbAttachmentSetup_operator_delete {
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

void hkbAttachmentSetup_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbAttachmentSetup_operator_delete

// @f4 0x141ddfc70
namespace ns_hkbAttachmentSetup_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAttachmentSetup_scalar_deleting_dtor

// @f4 0x142af99c0
namespace ns_init_hkbAttachmentSetupClass {
extern unsigned char hkbAttachmentSetup_Default[];
extern unsigned char hkbAttachmentSetupEnums[];
extern unsigned char hkbAttachmentSetupClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbAttachmentSetupClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbAttachmentSetupClass()
{
    hkClass_ctor(hkbAttachmentSetupClass, "hkbAttachmentSetup", hkReferencedObjectClass_2, 48, 0, 0, hkbAttachmentSetupEnums, 1, hkbAttachmentSetupClass_Members, 8, hkbAttachmentSetup_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbAttachmentSetupClass

// @f4 0x142af9a40
namespace ns_init_hkbAttachmentSetupClass_Members {
extern uint64_t hkbAttachmentSetupAttachmentTypeEnum;
extern uint64_t hkbAttachmentSetupClass_Members_7_m_enum;

void init_hkbAttachmentSetupClass_Members()
{
    hkbAttachmentSetupClass_Members_7_m_enum = hkbAttachmentSetupAttachmentTypeEnum;
}
}   // namespace ns_init_hkbAttachmentSetupClass_Members

// @f4 0x142af9a50
namespace ns_init_hkbAttachmentSetupTypeInfo {
extern const char* hkbAttachmentSetupTypeInfo;
extern const char* hkbAttachmentSetupTypeInfo_m_scopedName;
extern void* hkbAttachmentSetupTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbAttachmentSetupTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbAttachmentSetupTypeInfo_m_vtable;
extern unsigned __int64 hkbAttachmentSetupTypeInfo_m_size;
void* getVtablehkbAttachmentSetup();
void finishLoadedObjecthkbAttachmentSetup(void* apObject);
void cleanupLoadedObjecthkbAttachmentSetup(void* apObject);

void init_hkbAttachmentSetupTypeInfo()
{
	void* pType = getVtablehkbAttachmentSetup();
	hkbAttachmentSetupTypeInfo = "hkbAttachmentSetup";
	hkbAttachmentSetupTypeInfo_m_scopedName = "!hkbAttachmentSetup";
	hkbAttachmentSetupTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAttachmentSetup;
	hkbAttachmentSetupTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAttachmentSetup;
	hkbAttachmentSetupTypeInfo_m_vtable = pType;
	hkbAttachmentSetupTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbAttachmentSetupTypeInfo
