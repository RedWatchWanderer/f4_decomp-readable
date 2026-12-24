// Functions of Havok/behavior/behavior/classes/reflections/hkbScriptConditionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6340
namespace ns_finishLoadedObjecthkbScriptCondition {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hkbScriptCondition_vftable[];

void finishLoadedObjecthkbScriptCondition(uint64_t arg1)
{
    if (!(arg1 == 0)) {
        *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(hkbScriptCondition_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((arg1 + 16));
    }
}
}   // namespace ns_finishLoadedObjecthkbScriptCondition

// @f4 0x141de6370
namespace ns_cleanupLoadedObjecthkbScriptCondition {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbScriptCondition(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbScriptCondition

// @f4 0x141de6380
namespace ns_getVtablehkbScriptCondition {
// src: PC_PDB_2019 0x141de6380

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);

private:
    char m_pad[8];
};

class hkbScriptCondition
{
public:
    hkbScriptCondition(hkFinishLoadedObjectFlag flag) : m_name(flag) {}

    virtual void Slot0();

private:
    char m_pad[0x8];
    hkStringPtr m_name;

};

const void* getVtablehkbScriptCondition()
{
    hkbScriptCondition u((hkFinishLoadedObjectFlag()));
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkbScriptCondition

// @f4 0x141de63b0
namespace ns_hkbScriptCondition_ctor {
// src: PC_PDB_2019 0x141de63b0
// hkbScriptCondition constructor: installs the vtable and starts the string member empty.

class hkFinishLoadedObjectFlag
{
public:
	int m_finishing;
};

class __declspec(align(16)) hkStringPtr
{
public:
	hkStringPtr(hkFinishLoadedObjectFlag flag);
};

class hkbScriptCondition
{
public:
	hkbScriptCondition(hkFinishLoadedObjectFlag flag);

	virtual ~hkbScriptCondition();

	hkStringPtr m_string;   // 0x10
};

hkbScriptCondition::hkbScriptCondition(hkFinishLoadedObjectFlag flag)
	: m_string(flag)
{
}
}   // namespace ns_hkbScriptCondition_ctor

// @f4 0x141de63e0
namespace ns_hkbScriptCondition_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkbScriptCondition_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbScriptCondition_dtor

// @f4 0x141de6420
namespace ns_hkbScriptCondition_operator_delete {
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

void hkbScriptCondition_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbScriptCondition_operator_delete

// @f4 0x141de64e0
namespace ns_hkbScriptCondition_requiresLua {
// Constant affirmative answer for the interior-cell world location query.
bool hkbScriptCondition_requiresLua()
{
    return true;
}
}   // namespace ns_hkbScriptCondition_requiresLua

// @f4 0x142afecc0
namespace ns_init_hkbScriptConditionClass {
extern unsigned char hkbScriptConditionClass_Members[];
extern unsigned char hkbConditionClass[];
extern unsigned char hkbScriptConditionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbScriptConditionClass()
{
    hkClass_ctor(hkbScriptConditionClass, "hkbScriptCondition", hkbConditionClass, 24, 0, 0, 0, 0, hkbScriptConditionClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbScriptConditionClass

// @f4 0x142afed30
namespace ns_init_hkbScriptConditionTypeInfo {
extern const char* hkbScriptConditionTypeInfo;
extern const char* hkbScriptConditionTypeInfo_m_scopedName;
extern void* hkbScriptConditionTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbScriptConditionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbScriptConditionTypeInfo_m_vtable;
extern unsigned __int64 hkbScriptConditionTypeInfo_m_size;
void* getVtablehkbScriptCondition_hkbScriptConditionReflection();
void finishLoadedObjecthkbScriptCondition(void* apObject);
void cleanupLoadedObjecthkbScriptCondition(void* apObject);

void init_hkbScriptConditionTypeInfo()
{
	void* pType = getVtablehkbScriptCondition_hkbScriptConditionReflection();
	hkbScriptConditionTypeInfo = "hkbScriptCondition";
	hkbScriptConditionTypeInfo_m_scopedName = "!hkbScriptCondition";
	hkbScriptConditionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbScriptCondition;
	hkbScriptConditionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbScriptCondition;
	hkbScriptConditionTypeInfo_m_vtable = pType;
	hkbScriptConditionTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbScriptConditionTypeInfo
