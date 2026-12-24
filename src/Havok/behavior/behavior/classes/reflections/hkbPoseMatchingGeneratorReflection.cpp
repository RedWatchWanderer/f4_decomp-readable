// Functions of Havok/behavior/behavior/classes/reflections/hkbPoseMatchingGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1418d14a0
namespace ns_hkbPoseMatchingGenerator_staticClass {
extern unsigned char hkbPoseMatchingGeneratorClass[];

void* hkbPoseMatchingGenerator_staticClass()
{
    return hkbPoseMatchingGeneratorClass;
}
}   // namespace ns_hkbPoseMatchingGenerator_staticClass

// @f4 0x1418d14b0
namespace ns_finishLoadedObjecthkbPoseMatchingGenerator {
extern uint8_t hkbPoseMatchingGenerator_vftable[];
extern void hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag(void);

void finishLoadedObjecthkbPoseMatchingGenerator(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag();
    *argument1 = reinterpret_cast<uint64_t>(hkbPoseMatchingGenerator_vftable);
  }
  return;
}
}   // namespace ns_finishLoadedObjecthkbPoseMatchingGenerator

// @f4 0x1418d14e0
namespace ns_cleanupLoadedObjecthkbPoseMatchingGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbPoseMatchingGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbPoseMatchingGenerator

// @f4 0x1418d14f0
namespace ns_getVtablehkbPoseMatchingGenerator {
class hkFinishLoadedObjectFlag
{
public:
    int m_value;  // 0x00
};

class hkbBlenderGenerator
{
public:
    hkbBlenderGenerator(hkFinishLoadedObjectFlag flag);

    virtual void Unk00();
};

class hkbPoseMatchingGenerator : public hkbBlenderGenerator
{
public:
    hkbPoseMatchingGenerator(hkFinishLoadedObjectFlag flag) : hkbBlenderGenerator(flag) {}

    uint8_t m_pad[0x128];  // 0x08
};

void* getVtablehkbPoseMatchingGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbPoseMatchingGenerator temp(flag);
    return *(void**)&temp;
}
}   // namespace ns_getVtablehkbPoseMatchingGenerator

// @f4 0x1418d1580
namespace ns_hkbPoseMatchingGenerator_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbPoseMatchingGenerator_vftable[];
void hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbPoseMatchingGenerator_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkbBlenderGenerator_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbPoseMatchingGenerator_vftable;
    return apArg1;
}
}   // namespace ns_hkbPoseMatchingGenerator_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418d15c0
namespace ns_hkbPoseMatchingGenerator_operator_delete {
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

void hkbPoseMatchingGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbPoseMatchingGenerator_operator_delete

// @f4 0x1418d1610
namespace ns_hkbPoseMatchingGenerator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbPoseMatchingGenerator_dtor(void* self);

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
    hkbPoseMatchingGenerator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x130 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbPoseMatchingGenerator_scalar_deleting_dtor

// @f4 0x142ae2910
namespace ns_init_hkbPoseMatchingGenerator_Members {
extern uint64_t hkbPoseMatchingGeneratorModeEnum;
extern uint64_t hkbPoseMatchingGenerator_Members_11_m_enum;

void init_hkbPoseMatchingGenerator_Members()
{
    hkbPoseMatchingGenerator_Members_11_m_enum = hkbPoseMatchingGeneratorModeEnum;
}
}   // namespace ns_init_hkbPoseMatchingGenerator_Members

// @f4 0x142ae2920
namespace ns_init_hkbPoseMatchingGeneratorClass {
extern unsigned char hkbPoseMatchingGeneratorEnums[];
extern const char hkbPoseMatchingGenerator_Default[];
extern unsigned char hkbPoseMatchingGenerator_Members[];
extern unsigned char hkbPoseMatchingGeneratorClass[];
extern unsigned char hkbBlenderGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbPoseMatchingGeneratorClass()
{
    hkClass_ctor(hkbPoseMatchingGeneratorClass, "hkbPoseMatchingGenerator", hkbBlenderGeneratorClass, 304, 0, 0, hkbPoseMatchingGeneratorEnums, 1, hkbPoseMatchingGenerator_Members, 18, hkbPoseMatchingGenerator_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbPoseMatchingGeneratorClass

// @f4 0x142ae29a0
namespace ns_init_hkbPoseMatchingGeneratorTypeInfo {
void* getVtablehkbPoseMatchingGenerator();
void finishLoadedObjecthkbPoseMatchingGenerator();
void cleanupLoadedObjecthkbPoseMatchingGenerator();

extern const char* hkbPoseMatchingGeneratorTypeInfo;
extern const char* hkbPoseMatchingGeneratorTypeInfo_m_scopedName;
extern void (*hkbPoseMatchingGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbPoseMatchingGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbPoseMatchingGeneratorTypeInfo_m_vtable;
extern uint64_t hkbPoseMatchingGeneratorTypeInfo_m_size;

// Static initializer: fills the class description record for hkbPoseMatchingGenerator.
void init_hkbPoseMatchingGeneratorTypeInfo()
{
    void* parent = getVtablehkbPoseMatchingGenerator();
    hkbPoseMatchingGeneratorTypeInfo_m_size = 0x130;
    hkbPoseMatchingGeneratorTypeInfo = "hkbPoseMatchingGenerator";
    hkbPoseMatchingGeneratorTypeInfo_m_scopedName = "!hkbPoseMatchingGenerator";
    hkbPoseMatchingGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbPoseMatchingGenerator;
    hkbPoseMatchingGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbPoseMatchingGenerator;
    hkbPoseMatchingGeneratorTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbPoseMatchingGeneratorTypeInfo
