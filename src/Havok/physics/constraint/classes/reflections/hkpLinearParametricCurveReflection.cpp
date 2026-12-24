// Functions of Havok/physics/constraint/classes/reflections/hkpLinearParametricCurveReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df2710
namespace ns_hkpLinearParametricCurve_staticClass {
extern unsigned char hkpLinearParametricCurveClass[];

void* hkpLinearParametricCurve_staticClass()
{
    return hkpLinearParametricCurveClass;
}
}   // namespace ns_hkpLinearParametricCurve_staticClass

// @f4 0x141df2720
namespace ns_finishLoadedObjecthkpLinearParametricCurve {
extern uint8_t hkpLinearParametricCurve_vftable;

void finishLoadedObjecthkpLinearParametricCurve(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkpLinearParametricCurve_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkpLinearParametricCurve

// @f4 0x141df2740
namespace ns_cleanupLoadedObjecthkpLinearParametricCurve {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkpLinearParametricCurve(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpLinearParametricCurve

// @f4 0x141df2750
namespace ns_getVtablehkpLinearParametricCurve {
extern unsigned char hkpLinearParametricCurve_vftable[];

void* getVtablehkpLinearParametricCurve()
{
    return hkpLinearParametricCurve_vftable;
}
}   // namespace ns_getVtablehkpLinearParametricCurve

// @f4 0x141df2760
namespace ns_hkpLinearParametricCurve_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpLinearParametricCurve_vftable[];

Object* hkpLinearParametricCurve_ctor(Object* apArg1)
{
    apArg1->m0 = hkpLinearParametricCurve_vftable;
    return apArg1;
}
}   // namespace ns_hkpLinearParametricCurve_ctor_hkFinishLoadedObjectFlag

// @f4 0x141df2770
namespace ns_hkpParametricCurve_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpParametricCurve_vftable[];

Object* hkpParametricCurve_ctor(Object* apArg1)
{
    apArg1->m0 = hkpParametricCurve_vftable;
    return apArg1;
}
}   // namespace ns_hkpParametricCurve_ctor

// @f4 0x141df2780
namespace ns_hkpLinearParametricCurve_dtor {
// src: reasoned 0x141df2780
class hkMemoryAllocator {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void* p, int size);
};
extern char hkContainerHeapAllocator_s_alloc[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hkbBlenderGeneratorInternalState_x {
    void* vt; int ref; int pad; char pad2[0x20];
    hkArrayRaw children;
    hkArrayRaw weights;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void hkpLinearParametricCurve_dtor(hkbBlenderGeneratorInternalState_x* self)
{
    hkArrayClear(self->weights, 4);
    hkArrayClear(self->children, 16);
    new ((void*)self) hkBaseObject();
}
}   // namespace ns_hkpLinearParametricCurve_dtor

// @f4 0x141df2840
namespace ns_hkpLinearParametricCurve_operator_delete {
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

void hkpLinearParametricCurve_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpLinearParametricCurve_operator_delete

// @f4 0x141df2890
namespace ns_hkpParametricCurve_operator_delete {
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

void hkpParametricCurve_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpParametricCurve_operator_delete

// @f4 0x141df28e0
namespace ns_hkpLinearParametricCurve_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkpLinearParametricCurve_dtor(void* self);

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
    hkpLinearParametricCurve_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpLinearParametricCurve_scalar_deleting_dtor

// @f4 0x141df2940
namespace ns_hkpParametricCurve_scalar_deleting_dtor {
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
}   // namespace ns_hkpParametricCurve_scalar_deleting_dtor

// @f4 0x142b08aa0
namespace ns_init_hkpLinearParametricCurveClass {
extern unsigned char hkpLinearParametricCurveClass_Members[];
extern unsigned char hkpParametricCurveClass[];
extern unsigned char hkpLinearParametricCurveClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpLinearParametricCurveClass()
{
    hkClass_ctor(hkpLinearParametricCurveClass, "hkpLinearParametricCurve", hkpParametricCurveClass, 80, 0, 0, 0, 0, hkpLinearParametricCurveClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpLinearParametricCurveClass

// @f4 0x142b08b10
namespace ns_init_hkpLinearParametricCurveTypeInfo {
extern const void* hkpLinearParametricCurveTypeInfo;
extern const void* hkpLinearParametricCurveTypeInfo_m_scopedName;
extern void (*hkpLinearParametricCurveTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkpLinearParametricCurveTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkpLinearParametricCurveTypeInfo_m_vtable;
extern unsigned __int64 hkpLinearParametricCurveTypeInfo_m_size;
extern char str_hkpLinearParametricCurve[];
extern char str_hkpLinearParametricCurve_2[];
void* getVtablehkpLinearParametricCurve();
void finishLoadedObjecthkpLinearParametricCurve();
void cleanupLoadedObjecthkpLinearParametricCurve();

void init_hkpLinearParametricCurveTypeInfo()
{
	void* pResult = getVtablehkpLinearParametricCurve();
	hkpLinearParametricCurveTypeInfo = str_hkpLinearParametricCurve;
	hkpLinearParametricCurveTypeInfo_m_scopedName = str_hkpLinearParametricCurve_2;
	hkpLinearParametricCurveTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpLinearParametricCurve;
	hkpLinearParametricCurveTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpLinearParametricCurve;
	hkpLinearParametricCurveTypeInfo_m_vtable = pResult;
	hkpLinearParametricCurveTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkpLinearParametricCurveTypeInfo
