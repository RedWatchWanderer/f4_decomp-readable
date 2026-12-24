// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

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
