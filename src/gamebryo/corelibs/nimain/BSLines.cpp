// Functions of gamebryo/corelibs/nimain/BSLines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x1429765f0
namespace ns_BSLines_CopyMembers {
uint64_t BSGeometry_CopyMembers();
uint64_t BSGeometry_SetRendererData(uint64_t, uint64_t);
class DispatchInterface1429765f0_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1429765f0_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t IRendererResourceManager_pInstance;

uint32_t BSLines_CopyMembers(uint64_t arg1, uint64_t arg2)
{
    BSGeometry_CopyMembers();
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg2 + 0x148);
    if (!(value211 == 0)) {
        const uint64_t value331 = IRendererResourceManager_pInstance;
        const uint64_t value401 = *reinterpret_cast<const uint64_t*>(value331);
        reinterpret_cast<DispatchInterface1429765f0_2b*>(value331)->Invoke(value211);
    }
    const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    if (!(value491 == 0)) {
        const uint64_t value611 = IRendererResourceManager_pInstance;
        const uint64_t value681 = *reinterpret_cast<const uint64_t*>(value611);
        reinterpret_cast<DispatchInterface1429765f0_47*>(value611)->Invoke(value491);
    }
    const uint64_t value771 = *reinterpret_cast<const uint64_t*>(arg1 + 0x148);
    BSGeometry_SetRendererData(arg2, value771);
    const uint16_t value921 = *reinterpret_cast<const uint16_t*>(arg1 + 0x160);
    *reinterpret_cast<uint16_t*>(arg2 + 0x160) = static_cast<uint16_t>(static_cast<uint32_t>(value921));
    const uint16_t value1061 = *reinterpret_cast<const uint16_t*>(arg1 + 0x162);
    *reinterpret_cast<uint16_t*>(arg2 + 0x162) = static_cast<uint16_t>(static_cast<uint32_t>(value1061));
    return static_cast<uint32_t>(value1061);
}
}   // namespace ns_BSLines_CopyMembers

// @f4 0x142976680
namespace ns_BSLines_ctor_void_u_int64_u_int_u_int {
class BSGeometry
{
public:
    virtual ~BSGeometry();

protected:
    BSGeometry(void* apRendererData, unsigned __int64 auiVertexDesc);

public:
    char geometryState[0x150];
    unsigned char ucType;
};

class BSLines : public BSGeometry
{
public:
    BSLines(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount);
    virtual ~BSLines();

    unsigned short usLineCount;
    unsigned short usVertexCount;
};

// src: PC_PDB_2019 0x142976680
BSLines::BSLines(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiLineCount)
    : BSGeometry(apRendererData, auiVertexDesc),
      usLineCount((unsigned short)auiLineCount),
      usVertexCount((unsigned short)auiVertexCount)
{
    ucType = 12;
}
}   // namespace ns_BSLines_ctor_void_u_int64_u_int_u_int

// @f4 0x1429766d0
namespace ns_BSLines_ctor_void {
// src: RTTI and the vftable ??_7BSLines@@6B@ in the executable identify this as
// the default constructor of BSLines, built on the engine's shared base helper.
class BSLines;

extern "C" void* BSGeometry_ctor_void(const void* obj);

struct BaseHelper {
    BaseHelper(void* self);
};

// The leading bytes hold the vftable pointer; declared member offsets therefore
// run eight bytes behind their positions in the complete object.
class BSLines : public BaseHelper {
public:
    BSLines();
    virtual void Unk00();

    char pad0[0x150];
    uint8_t state;          // 0x158
    char pad1[7];
    uint32_t count;         // 0x160
};

inline BaseHelper::BaseHelper(void* self)
{
    BSGeometry_ctor_void(self);
}

BSLines::BSLines() : BaseHelper(this)
{
    state = 0xc;
    memset(&count, 0, sizeof(count));
}
}   // namespace ns_BSLines_ctor_void

// @f4 0x142976710
namespace ns_BSLines_dtor {
extern "C" void* BSLines_vftable;
extern "C" void* IRendererResourceManager_pInstance;
extern "C" void BSGeometry_SetRendererData(void* self, void* ptr);
extern "C" void BSGeometry_dtor(void* self);

extern "C" void BSLines_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x148);
    *reinterpret_cast<void**>(p) = &BSLines_vftable;
    if (ptr != nullptr) {
        void* mgr = IRendererResourceManager_pInstance;
        void** vtable = *reinterpret_cast<void***>(mgr);
        typedef void (*FreeFunc)(void*, void*);
        FreeFunc func = reinterpret_cast<FreeFunc>(vtable[0x17]);
        func(mgr, ptr);
        BSGeometry_SetRendererData(self, nullptr);
    }
    BSGeometry_dtor(self);
}
}   // namespace ns_BSLines_dtor

// @f4 0x142976760
namespace ns_BSLines_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x140];
    void* m148; // +0x148
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void* vf23(void*);
};

extern Object2* IRendererResourceManager_pInstance;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSLines_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Object*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSGeometry_dtor(Object*);
void* BSGeometry_SetRendererData(Object*, int);

Object* BSLines_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* value = apArg1->m148;
    apArg1->m0 = BSLines_vftable;
    if (value != 0)
    {
        IRendererResourceManager_pInstance->vf23(value);
        BSGeometry_SetRendererData(apArg1, 0);
    }
    BSGeometry_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSLines_scalar_deleting_dtor

// @f4 0x1429767f0
namespace ns_BSLines_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSLines_ms_RTTI;

class BSLines {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSLines::GetRTTI() const
{
    return &BSLines_ms_RTTI;
}
}   // namespace ns_BSLines_GetRTTI

// @f4 0x142976800
namespace ns_BSLines_IsLinesGeom {
class BSLines;

BSLines* BSLines_IsLinesGeom(BSLines* self)
{
    return self;
}
}   // namespace ns_BSLines_IsLinesGeom

// @f4 0x142b51470
namespace ns_init_BSLines_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSLines_ms_RTTI;
extern TypeInfo BSGeometry_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSLines type by name.  src: STRING "BSLines"
void init_BSLines_ms_RTTI()
{
    NiRTTI_ctor(&BSLines_ms_RTTI, "BSLines", &BSGeometry_ms_RTTI);
}
}   // namespace ns_init_BSLines_ms_RTTI
