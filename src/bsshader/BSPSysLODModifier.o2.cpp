// Functions of bsshader/BSPSysLODModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <d3d11.h>
#include <type_traits>

// @f4 0x1428c8040
namespace ns_BSPSysLODModifier_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	unsigned int u3c;
};
extern void* BSPSysLODModifier_vftable[];
void NiPSysModifier_ctor_void(Object* apThis);

Object* BSPSysLODModifier_ctor_void(Object* apThis)
{
	NiPSysModifier_ctor_void(apThis);
	apThis->pVtable = BSPSysLODModifier_vftable;
	apThis->u30 = 0x3f800000;
	apThis->u34 = 0x3f800000;
	apThis->u38 = 0x3f800000;
	apThis->u3c = 0x3f800000;
	return apThis;
}
}   // namespace ns_BSPSysLODModifier_ctor_void

// @f4 0x1428c8090
namespace ns_CreateNS_BSPSysLODModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysLODModifier_CreateObject();

void CreateNS_BSPSysLODModifier_Create(void)
{
    BSPSysLODModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSPSysLODModifier_Create

// @f4 0x1428c80b0
namespace ns_BSPSysLODModifier_scalar_deleting_dtor {
struct MemoryManager;
class NiPSysModifier;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void NiPSysModifier_dtor(NiPSysModifier* modifier);

NiPSysModifier* BSPSysLODModifier_scalar_deleting_dtor(NiPSysModifier* modifier, uint32_t flags)
{
    NiPSysModifier_dtor(modifier);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, modifier, false);
    }
    return modifier;
}
}   // namespace ns_BSPSysLODModifier_scalar_deleting_dtor

// @f4 0x1428c8110
namespace ns_BSPSysLODModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSPSysLODModifier_ms_RTTI;

class BSPSysLODModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysLODModifier::GetRTTI() const
{
    return &BSPSysLODModifier_ms_RTTI;
}
}   // namespace ns_BSPSysLODModifier_GetRTTI

// @f4 0x1428c8120
namespace ns_NiParticleSystem_SetLODEmitScale {
// A float kept in a one-member struct.
struct NiParticleSystem_SetLODEmitScale_Value
{
    float value;
};

// Reasoned: sets the value at 0x188, keeping the old one at 0x18c.
struct NiParticleSystem_SetLODEmitScale_Object
{
    void NiParticleSystem_SetLODEmitScale(float value);

    uint8_t unk000[0x188];
    NiParticleSystem_SetLODEmitScale_Value current;  // 0x188
    NiParticleSystem_SetLODEmitScale_Value previous; // 0x18c
};

void NiParticleSystem_SetLODEmitScale_Object::NiParticleSystem_SetLODEmitScale(float value)
{
    NiParticleSystem_SetLODEmitScale_Value old = current;
    current.value = value;
    previous = old;
}
}   // namespace ns_NiParticleSystem_SetLODEmitScale

// @f4 0x1428c8140
namespace ns_NiParticleSystem_SetLODSizeScale {
void NiParticleSystem_SetLODSizeScale(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x190) = value;
}
}   // namespace ns_NiParticleSystem_SetLODSizeScale
