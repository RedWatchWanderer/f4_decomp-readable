// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultEngineReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e08700
namespace ns_finishLoadedObjecthknpVehicleDefaultEngine {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpVehicleDefaultEngine_vftable;

void finishLoadedObjecthknpVehicleDefaultEngine(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultEngine_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDefaultEngine

// @f4 0x141e08720
namespace ns_cleanupLoadedObjecthknpVehicleDefaultEngine {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultEngine(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultEngine

// @f4 0x141e08730
namespace ns_getVtablehknpVehicleDefaultEngine {
extern unsigned char hknpVehicleDefaultEngine_vftable[];

void* getVtablehknpVehicleDefaultEngine()
{
    return hknpVehicleDefaultEngine_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultEngine

// @f4 0x141e08740
namespace ns_hknpVehicleDefaultEngine_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultEngine_vftable[];

Object* hknpVehicleDefaultEngine_ctor(Object* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultEngine_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultEngine_ctor

// @f4 0x141e08750
namespace ns_hknpVehicleEngine_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleEngine_vftable[];

Object* hknpVehicleEngine_ctor(Object* apArg1)
{
    apArg1->m0 = hknpVehicleEngine_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleEngine_ctor

// @f4 0x141e08760
namespace ns_hknpVehicleDefaultEngine_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDefaultEngine_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDefaultEngine_dtor

// @f4 0x141e08770
namespace ns_hknpVehicleEngine_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleEngine_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleEngine_dtor

// @f4 0x141e08780
namespace ns_hknpVehicleDefaultEngine_operator_new {
// src: PC_PDB_2019 0x141e08780
class hknpVehicleDefaultEngine {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDefaultEngine::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hknpVehicleDefaultEngine_operator_new

// @f4 0x141e08790
namespace ns_hknpVehicleDefaultEngine_operator_delete {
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

void hknpVehicleDefaultEngine_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleDefaultEngine_operator_delete

// @f4 0x141e087e0
namespace ns_hknpVehicleEngine_operator_delete {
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

void hknpVehicleEngine_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleEngine_operator_delete

// @f4 0x141e08830
namespace ns_hknpVehicleDefaultEngine_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleDefaultEngine_scalar_deleting_dtor

// @f4 0x141e08890
namespace ns_hknpVehicleEngine_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleEngine_scalar_deleting_dtor

// @f4 0x142b12230
namespace ns_init_hknpVehicleDefaultEngineClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

void hkClass_ctor(hkClass* klass, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                   int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                   uint32_t flags, uint32_t version);

extern hkClass hknpVehicleDefaultEngineClass;                // hknpVehicleDefaultEngineClass
extern hkClass hknpVehicleEngineClass;                // its parent class
extern const hkClassMember hknpVehicleDefaultEngineClass_Members[]; // its member table

// src: STRING "hknpVehicleDefaultEngine" (static construction of its reflection class)
void InitHknpVehicleDefaultEngineClass()
{
    hkClass_ctor(&hknpVehicleDefaultEngineClass, "hknpVehicleDefaultEngine", &hknpVehicleEngineClass, 0x38, 0, 0, 0, 0, hknpVehicleDefaultEngineClass_Members, 10, 0, 0,
                  0, 0);
}
}   // namespace ns_init_hknpVehicleDefaultEngineClass

// @f4 0x142b122a0
namespace ns_init_hknpVehicleDefaultEngineTypeInfo {
extern const void* hknpVehicleDefaultEngineTypeInfo;
extern const void* hknpVehicleDefaultEngineTypeInfo_m_scopedName;
extern void (*hknpVehicleDefaultEngineTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpVehicleDefaultEngineTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpVehicleDefaultEngineTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleDefaultEngineTypeInfo_m_size;
extern char str_hknpVehicleDefaultEngine[];
extern char str_hknpVehicleDefaultEngine_2[];
void* getVtablehknpVehicleDefaultEngine();
void finishLoadedObjecthknpVehicleDefaultEngine();
void cleanupLoadedObjecthknpVehicleDefaultEngine();

void init_hknpVehicleDefaultEngineTypeInfo()
{
	void* pResult = getVtablehknpVehicleDefaultEngine();
	hknpVehicleDefaultEngineTypeInfo = str_hknpVehicleDefaultEngine;
	hknpVehicleDefaultEngineTypeInfo_m_scopedName = str_hknpVehicleDefaultEngine_2;
	hknpVehicleDefaultEngineTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultEngine;
	hknpVehicleDefaultEngineTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultEngine;
	hknpVehicleDefaultEngineTypeInfo_m_vtable = pResult;
	hknpVehicleDefaultEngineTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hknpVehicleDefaultEngineTypeInfo
