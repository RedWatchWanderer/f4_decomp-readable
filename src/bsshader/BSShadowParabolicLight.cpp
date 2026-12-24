// Functions of bsshader/BSShadowParabolicLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1428dad50
namespace ns_BSShadowParabolicLight_dtor {
uint64_t BSShadowLight_dtor(uint64_t);
class DispatchInterface_2e {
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
    virtual void ReservedSlot23() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char BSShadowParabolicLight_vftable[];

uint64_t BSShadowParabolicLight_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSShadowParabolicLight_vftable);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(value191 + 0xe0);
    if (!(value261 == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value261);
        reinterpret_cast<DispatchInterface_2e*>(value261)->Invoke(1);
    }
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
    *reinterpret_cast<uint64_t*>(value521 + 0xe0) = static_cast<uint64_t>(0);
    const uint32_t value681 = *reinterpret_cast<const uint32_t*>(arg1 + 0x190);
    *reinterpret_cast<uint64_t*>(arg1 + 0x140) = static_cast<uint64_t>(0);
    if (!(value681 != 2)) {
        const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1 + 0x198);
        *reinterpret_cast<uint64_t*>(value841 + 0x1d0) = static_cast<uint64_t>(0);
    }
    return BSShadowLight_dtor(arg1);
}
}   // namespace ns_BSShadowParabolicLight_dtor

// @f4 0x1428db720
namespace ns_BSShadowParabolicLight_Render {
extern float BSShadowParabolicLight_fCurrentRenderRadius;  // the parabolic shadow range shared with the shaders (-1 when none)
extern float BSShadowParabolicLight_fCurrentDir;  // the facing of the parabolic map being drawn (+1 front, -1 back)

// src: reasoned layout. One shadow map of the light (0xF0 bytes).
struct ParabolicShadowMap {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
};

// src: reasoned layout. The light's shadow parameters (the range at +0x138).
struct ParabolicShadowParams {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    float range;  // 138
};

// src: RTTI (.?AVBSShadowParabolicLight@@); fields from this function
class BSShadowParabolicLight {
public:
    virtual ~BSShadowParabolicLight();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    ParabolicShadowParams* params;   // B8
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    uint32_t mapCount;               // 190
    uint32_t unk194;
    ParabolicShadowMap* maps;        // 198
};

void BSShadowLight_RenderShadowMap(BSShadowParabolicLight* light, ParabolicShadowMap* map);  // renders one shadow map

// src: RTTI (slot 10 of BSShadowParabolicLight's vtable) and a reasoned name. Renders the shadow maps selected in mask,
// the second facing backwards, with the light's range published for the shaders while each is drawn.
void RenderShadowMaps(BSShadowParabolicLight* light, uint32_t mask)
{
    for (uint32_t i = 0; i < light->mapCount; ++i) {
        if (mask & (1 << i)) {
            BSShadowParabolicLight_fCurrentDir = -1.0f;
            if (i != 1) {
                BSShadowParabolicLight_fCurrentDir = 1.0f;
            }
            BSShadowParabolicLight_fCurrentRenderRadius = light->params->range;
            BSShadowLight_RenderShadowMap(light, &light->maps[i]);
            BSShadowParabolicLight_fCurrentRenderRadius = -1.0f;
        }
    }
}
}   // namespace ns_BSShadowParabolicLight_Render

// @f4 0x1428db7d0
namespace ns_BSShadowParabolicLight_lambda_0bcdae91_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSShadowParabolicLight_lambda_0bcdae91_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BSShadowParabolicLight_lambda_0bcdae91_operator_call

// @f4 0x1428db860
namespace ns_BSShadowParabolicLight_lambda_5837d9fb_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShadowParabolicLight_lambda_5837d9fb_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_BSShadowParabolicLight_lambda_5837d9fb_operator_call

// @f4 0x1428db880
namespace ns_BSShadowParabolicLight_lambda_5837d9fb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShadowParabolicLight_lambda_5837d9fb_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_BSShadowParabolicLight_lambda_5837d9fb_helper_func_cdecl

// @f4 0x1428db8d0
namespace ns_BSShadowParabolicLight_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSShadowParabolicLight_dtor(void*, int);

void* BSShadowParabolicLight_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShadowParabolicLight_dtor(apArg1, apArg2);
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
}   // namespace ns_BSShadowParabolicLight_scalar_deleting_dtor

// @f4 0x1428db930
namespace ns_BSShadowParabolicLight_GetIsDualParabolicLight {
struct Light
{
    char pad[0x190];
    int mode;
};

bool BSShadowParabolicLight_GetIsDualParabolicLight(Light* self)
{
    return self->mode == 2;
}
}   // namespace ns_BSShadowParabolicLight_GetIsDualParabolicLight

// @f4 0x1428db940
namespace ns_BSShadowParabolicLight_GetIsOmniLight {
struct Object {
    char pad00[0x190];
    uint32_t state;  // 190
};

// True when the state at +0x190 is 2.
bool BSShadowParabolicLight_GetIsOmniLight(Object* object)
{
    return object->state == 2;
}
}   // namespace ns_BSShadowParabolicLight_GetIsOmniLight

// @f4 0x1428db950
namespace ns_BSShadowParabolicLight_GetIsParabolicLight {
class BSShadowParabolicLight;

bool BSShadowParabolicLight_GetIsParabolicLight(const BSShadowParabolicLight*)
{
    return true;
}
}   // namespace ns_BSShadowParabolicLight_GetIsParabolicLight

// @f4 0x1428db960
namespace ns_BSShadowParabolicLight_GetNeedsClipPlanes {
class BSShadowParabolicLight;

bool BSShadowParabolicLight_GetNeedsClipPlanes(const BSShadowParabolicLight*)
{
    return true;
}
}   // namespace ns_BSShadowParabolicLight_GetNeedsClipPlanes

// @f4 0x1428db970
namespace ns_BSShadowParabolicLight_GetPassExtraParam {
class BSShadowParabolicLight;

int BSShadowParabolicLight_GetPassExtraParam(const BSShadowParabolicLight*)
{
    return 0;
}
}   // namespace ns_BSShadowParabolicLight_GetPassExtraParam

// @f4 0x142c0bc10
namespace ns_atexit_BSShadowParabolicLight_Accumulate_kpbculler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kpbculler;
void BSParabolicCullingProcess_dtor(void *object);

void atexit_BSShadowParabolicLight_Accumulate_kpbculler() { BSParabolicCullingProcess_dtor(&kpbculler); }
}   // namespace ns_atexit_BSShadowParabolicLight_Accumulate_kpbculler
