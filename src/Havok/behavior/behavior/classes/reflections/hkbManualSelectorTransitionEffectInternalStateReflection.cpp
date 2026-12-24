// Functions of Havok/behavior/behavior/classes/reflections/hkbManualSelectorTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de55a0
namespace ns_finishLoadedObjecthkbManualSelectorTransitionEffectInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbManualSelectorTransitionEffectInternalState_vftable;

void finishLoadedObjecthkbManualSelectorTransitionEffectInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbManualSelectorTransitionEffectInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbManualSelectorTransitionEffectInternalState

// @f4 0x141de55c0
namespace ns_cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState

// @f4 0x141de55d0
namespace ns_getVtablehkbManualSelectorTransitionEffectInternalState {
extern unsigned char hkbManualSelectorTransitionEffectInternalState_vftable[];

void* getVtablehkbManualSelectorTransitionEffectInternalState()
{
    return hkbManualSelectorTransitionEffectInternalState_vftable;
}
}   // namespace ns_getVtablehkbManualSelectorTransitionEffectInternalState

// @f4 0x141de55e0
namespace ns_hkbManualSelectorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbManualSelectorTransitionEffectInternalState_vftable[];

Object* hkbManualSelectorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkbManualSelectorTransitionEffectInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbManualSelectorTransitionEffectInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de55f0
namespace ns_hkbManualSelectorTransitionEffectInternalState_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbManualSelectorTransitionEffectInternalState_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbManualSelectorTransitionEffectInternalState_dtor

// @f4 0x141de5600
namespace ns_hkbManualSelectorTransitionEffectInternalState_operator_new_u_int64_void {
class hkbManualSelectorTransitionEffectInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbManualSelectorTransitionEffectInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbManualSelectorTransitionEffectInternalState_operator_new_u_int64_void

// @f4 0x141de5610
namespace ns_hkbManualSelectorTransitionEffectInternalState_operator_delete {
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

void hkbManualSelectorTransitionEffectInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbManualSelectorTransitionEffectInternalState_operator_delete

// @f4 0x141de5660
namespace ns_hkbManualSelectorTransitionEffectInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbManualSelectorTransitionEffectInternalState_scalar_deleting_dtor

// @f4 0x142afdc70
namespace ns_init_hkbManualSelectorTransitionEffectInternalStateClass {
void hkClass_ctor(void* record, const char* name, void* parent, uint32_t size, void* first, int firstCount, void* second, int secondCount, void* third, int thirdCount, void* fourth, void* fifth, int sixthCount, int flags);

extern char hkbManualSelectorTransitionEffectInternalStateClass;
extern char hkReferencedObjectClass_2;
extern char hkbManualSelectorTransitionEffectInternalStateClass_Members;

// Static initializer: registers the hkbManualSelectorTransitionEffectInternalState class description.
void init_hkbManualSelectorTransitionEffectInternalStateClass()
{
    hkClass_ctor(&hkbManualSelectorTransitionEffectInternalStateClass, "hkbManualSelectorTransitionEffectInternalState", &hkReferencedObjectClass_2, 0x18, 0, 0, 0, 0, &hkbManualSelectorTransitionEffectInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbManualSelectorTransitionEffectInternalStateClass

// @f4 0x142afdce0
namespace ns_init_hkbManualSelectorTransitionEffectInternalStateTypeInfo {
extern const char* hkbManualSelectorTransitionEffectInternalStateTypeInfo;
extern const char* hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_scopedName;
extern void* hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_size;
void* getVtablehkbManualSelectorTransitionEffectInternalState();
void finishLoadedObjecthkbManualSelectorTransitionEffectInternalState(void* apObject);
void cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState(void* apObject);

void init_hkbManualSelectorTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbManualSelectorTransitionEffectInternalState();
	hkbManualSelectorTransitionEffectInternalStateTypeInfo = "hkbManualSelectorTransitionEffectInternalState";
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_scopedName = "!hkbManualSelectorTransitionEffectInternalState";
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbManualSelectorTransitionEffectInternalState;
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbManualSelectorTransitionEffectInternalState;
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_vtable = pType;
	hkbManualSelectorTransitionEffectInternalStateTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbManualSelectorTransitionEffectInternalStateTypeInfo
