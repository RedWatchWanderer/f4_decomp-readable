// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4650
namespace ns_finishLoadedObjecthkbHandIkModifierHand {
// addr: 0x1419b5830
// src: RTTI

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* p);

void finishLoadedObjecthkbHandIkModifierHand(void* obj)
{
    if (obj != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((uint8_t*)obj + 0x58);
}
}   // namespace ns_finishLoadedObjecthkbHandIkModifierHand

// @f4 0x141de4670
namespace ns_cleanupLoadedObjecthkbHandIkModifierHand {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkbHandIkModifierHand(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m58);
}
}   // namespace ns_cleanupLoadedObjecthkbHandIkModifierHand

// @f4 0x141de4680
namespace ns_finishLoadedObjecthkbHandIkModifier {
void hkbHandIkModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbHandIkModifier(void* object)
{
    if (object != 0)
        hkbHandIkModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbHandIkModifier

// @f4 0x141de46a0
namespace ns_cleanupLoadedObjecthkbHandIkModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbHandIkModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbHandIkModifier

// @f4 0x141de46b0
namespace ns_getVtablehkbHandIkModifier {
// src: PC_PDB_2019 0x141de46b0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbHandIkModifier
{
public:
	hkbHandIkModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkbHandIkModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbHandIkModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbHandIkModifier

// @f4 0x141de46d0
namespace ns_hkbHandIkModifier_Hand_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbHandIkModifier_Hand_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m58);
    return apArg1;
}
}   // namespace ns_hkbHandIkModifier_Hand_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de4720
namespace ns_hkbHandIkModifier_Hand_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbHandIkModifier_Hand_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace ns_hkbHandIkModifier_Hand_operator_delete

// @f4 0x141de4760
namespace ns_hkbHandIkModifier_Hand_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkStringPtr_dtor(void* arg);

struct TaskData
{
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
    void* threadState;
};

struct Dispatcher
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* data, uint32_t size);
};

struct ThreadContext
{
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
    Dispatcher* dispatcher;
};

TaskData* hkbHandIkModifier_Hand_scalar_deleting_dtor(TaskData* task, uint32_t flags)
{
    hkStringPtr_dtor(&task->threadState);

    if ((flags & 1) != 0 && task != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Dispatcher* dispatcher = context->dispatcher;
        dispatcher->unk10(task, 0x60);
    }

    return task;
}
}   // namespace ns_hkbHandIkModifier_Hand_scalar_deleting_dtor

// @f4 0x142afcf50
namespace ns_init_hkbHandIkModifier_Members {
extern uint64_t hkbBlendCurveUtilsBlendCurveEnum;
extern uint64_t hkbHandIkModifier_Members_1_m_enum;

void init_hkbHandIkModifier_Members()
{
    hkbHandIkModifier_Members_1_m_enum = hkbBlendCurveUtilsBlendCurveEnum;
}
}   // namespace ns_init_hkbHandIkModifier_Members

// @f4 0x142afcf60
namespace ns_init_hkbHandIkModifierClass {
extern unsigned char hkbHandIkModifier_Default[];
extern unsigned char hkbHandIkModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbHandIkModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbHandIkModifierClass()
{
    hkClass_ctor(hkbHandIkModifierClass, "hkbHandIkModifier", hkbModifierClass, 128, 0, 0, 0, 0, hkbHandIkModifier_Members, 3, hkbHandIkModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbHandIkModifierClass

// @f4 0x142afcfd0
namespace ns_init_hkbHandIkModifierHandClass {
extern unsigned char hkbHandIkModifier_HandClass_Members[];
extern const char hkbHandIkModifierHand_Default[];
extern unsigned char hkbHandIkModifierHandClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbHandIkModifierHandClass()
{
    hkClass_ctor(hkbHandIkModifierHandClass, "hkbHandIkModifierHand", 0, 96, 0, 0, 0, 0, hkbHandIkModifier_HandClass_Members, 14, hkbHandIkModifierHand_Default, 0, 0, 4);
}
}   // namespace ns_init_hkbHandIkModifierHandClass

// @f4 0x142afd040
namespace ns_init_hkbHandIkModifierTypeInfo {
extern const void* hkbHandIkModifierTypeInfo;
extern const void* hkbHandIkModifierTypeInfo_m_scopedName;
extern void (*hkbHandIkModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbHandIkModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbHandIkModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbHandIkModifierTypeInfo_m_size;
extern char str_hkbHandIkModifier[];
extern char str_hkbHandIkModifier_2[];
void* getVtablehkbHandIkModifier();
void finishLoadedObjecthkbHandIkModifier();
void cleanupLoadedObjecthkbHandIkModifier();

void init_hkbHandIkModifierTypeInfo()
{
	void* pResult = getVtablehkbHandIkModifier();
	hkbHandIkModifierTypeInfo = str_hkbHandIkModifier;
	hkbHandIkModifierTypeInfo_m_scopedName = str_hkbHandIkModifier_2;
	hkbHandIkModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHandIkModifier;
	hkbHandIkModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHandIkModifier;
	hkbHandIkModifierTypeInfo_m_vtable = pResult;
	hkbHandIkModifierTypeInfo_m_size = 0x80;
}
}   // namespace ns_init_hkbHandIkModifierTypeInfo
