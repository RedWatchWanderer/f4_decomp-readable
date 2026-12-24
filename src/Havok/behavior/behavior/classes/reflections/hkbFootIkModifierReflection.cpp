// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>

// @f4 0x141de3e60
namespace ns_finishLoadedObjecthkbFootIkModifierLeg {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkModifierLeg() {
}
}   // namespace ns_finishLoadedObjecthkbFootIkModifierLeg

// @f4 0x141de3e70
namespace ns_cleanupLoadedObjecthkbFootIkModifierLeg {
// src: PC_PDB_2019 0x141de3e70

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger {
    uint8_t unk00[0x58];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkbFootIkModifierLeg

// @f4 0x141de3ee0
namespace ns_cleanupLoadedObjecthkbFootIkModifierInternalLegData {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbFootIkModifierInternalLegData() {
}
}   // namespace ns_cleanupLoadedObjecthkbFootIkModifierInternalLegData

// @f4 0x141de3ef0
namespace ns_finishLoadedObjecthkbFootIkModifier {
void hkbFootIkModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbFootIkModifier(void* object)
{
    if (object != 0)
        hkbFootIkModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbFootIkModifier

// @f4 0x141de3f10
namespace ns_cleanupLoadedObjecthkbFootIkModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbFootIkModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbFootIkModifier

// @f4 0x141de3f20
namespace ns_getVtablehkbFootIkModifier {
// src: PC_PDB_2019 0x141de3f20

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbFootIkModifier
{
public:
    hkbFootIkModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xe0];
};

void* getVtablehkbFootIkModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbFootIkModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbFootIkModifier

// @f4 0x141de3f50
namespace ns_hkbFootIkModifier_Leg_dtor {
// src: PC_PDB_2019 0x141de3f50

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger {
    uint8_t unk00[0x58];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_hkbFootIkModifier_Leg_dtor

// @f4 0x141de3fe0
namespace ns_hkbFootIkModifier_Leg_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbFootIkModifier_Leg_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return;
}
}   // namespace ns_hkbFootIkModifier_Leg_operator_delete

// @f4 0x141de4020
namespace ns_hkbFootIkModifier_Leg_scalar_deleting_dtor {
class hkbFootIkModifier_Leg {
public:
    char pad[0x58];
    hkReferencedObject* m_ground;
    char pad2[0x90 - 0x60];

    __forceinline void operator delete(void* p, hk_size_t) {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
};

// src: PC_PDB_2019 0x141de4020
extern "C" hkbFootIkModifier_Leg* hkbFootIkModifier_Leg_scalar_deleting_dtor(hkbFootIkModifier_Leg* self, unsigned int flags)
{
    hkReferencedObject** g = (hkReferencedObject**)((char*)self + 0x58);
    if (*g) (*g)->removeReference();
    *g = 0;
    if ((flags & 1) && self) {
        hkbFootIkModifier_Leg::operator delete(self, 0x90);
    }
    return self;
}
}   // namespace ns_hkbFootIkModifier_Leg_scalar_deleting_dtor

// @f4 0x142afc650
namespace ns_init_hkbFootIkModifier_Members {
extern uint64_t hkbFootIkModifierAlignModeEnum;
extern uint64_t hkbFootIkModifier_Members_15_m_enum;

void init_hkbFootIkModifier_Members()
{
    hkbFootIkModifier_Members_15_m_enum = hkbFootIkModifierAlignModeEnum;
}
}   // namespace ns_init_hkbFootIkModifier_Members

// @f4 0x142afc660
namespace ns_init_hkbFootIkModifierClass {
extern unsigned char hkbFootIkModifierEnums[];
extern unsigned char hkbFootIkModifier_Default[];
extern unsigned char hkbFootIkModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbFootIkModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkModifierClass()
{
    hkClass_ctor(hkbFootIkModifierClass, "hkbFootIkModifier", hkbModifierClass, 224, 0, 0, hkbFootIkModifierEnums, 1, hkbFootIkModifier_Members, 20, hkbFootIkModifier_Default, 0, 0, 4);
}
}   // namespace ns_init_hkbFootIkModifierClass

// @f4 0x142afc6e0
namespace ns_init_hkbFootIkModifierInternalLegDataClass {
extern unsigned char hkbFootIkModifier_InternalLegDataClass_Members[];
extern unsigned char hkbFootIkModifierInternalLegDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbFootIkModifierInternalLegDataClass()
{
    hkClass_ctor(hkbFootIkModifierInternalLegDataClass, "hkbFootIkModifierInternalLegData", 0, 32, 0, 0, 0, 0, hkbFootIkModifier_InternalLegDataClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbFootIkModifierInternalLegDataClass

// @f4 0x142afc750
namespace ns_init_hkbFootIkModifierLegClass {
extern unsigned char hkbFootIkModifier_LegClass_Members[];
extern const char hkbFootIkModifierLeg_Default[];
extern unsigned char hkbFootIkModifierLegClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbFootIkModifierLegClass()
{
    hkClass_ctor(hkbFootIkModifierLegClass, "hkbFootIkModifierLeg", 0, 144, 0, 0, 0, 0, hkbFootIkModifier_LegClass_Members, 17, hkbFootIkModifierLeg_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbFootIkModifierLegClass

// @f4 0x142afc7c0
namespace ns_init_hkbFootIkModifierTypeInfo {
extern const void* hkbFootIkModifierTypeInfo;
extern const void* hkbFootIkModifierTypeInfo_m_scopedName;
extern void (*hkbFootIkModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbFootIkModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbFootIkModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbFootIkModifierTypeInfo_m_size;
extern char str_hkbFootIkModifier[];
extern char str_hkbFootIkModifier_2[];
void* getVtablehkbFootIkModifier();
void finishLoadedObjecthkbFootIkModifier();
void cleanupLoadedObjecthkbFootIkModifier();

void init_hkbFootIkModifierTypeInfo()
{
	void* pResult = getVtablehkbFootIkModifier();
	hkbFootIkModifierTypeInfo = str_hkbFootIkModifier;
	hkbFootIkModifierTypeInfo_m_scopedName = str_hkbFootIkModifier_2;
	hkbFootIkModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbFootIkModifier;
	hkbFootIkModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbFootIkModifier;
	hkbFootIkModifierTypeInfo_m_vtable = pResult;
	hkbFootIkModifierTypeInfo_m_size = 0xe0;
}
}   // namespace ns_init_hkbFootIkModifierTypeInfo
