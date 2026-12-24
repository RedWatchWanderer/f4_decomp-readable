// Functions of shared/tesforms/world/TESWaterForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "Setting.h"
#include <math.h>

// @f4 0x14048aa30
namespace ns_TESWaterForm_GetPlaceableLODWater {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, unsigned size, unsigned align, bool zeroed);  // MemoryManager::Allocate  // src: PDB 1.10.155
struct TESWaterForm;  // src: PDB 1.10.155
struct TESObjectACTI* TESObjectACTI_ctor(struct TESObjectACTI* self);  // TESObjectACTI::TESObjectACTI  // src: PDB 1.10.155
void TESForm_SetTemporary(struct TESForm* self);  // TESForm::SetTemporary  // src: PDB 1.10.155

// Only the fields touched here are modelled; bases and other members are padding.  // src: PDB 1.10.155
struct TESObjectACTI
{
    uint8_t pad[0x138];
    TESWaterForm* pWaterForm;  // +0x138
    uint16_t uiFlags;          // +0x140
};

struct TESWaterForm
{
    uint8_t pad[0x1f0];
    TESObjectACTI* pPlaceableLODWater;  // +0x1f0
    TESObjectACTI* GetPlaceableLODWater();
};

// TESWaterForm::GetPlaceableLODWater  // src: PDB 1.10.155
TESObjectACTI* TESWaterForm::GetPlaceableLODWater()
{
    if (this->pPlaceableLODWater == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        TESObjectACTI* placeable = (TESObjectACTI*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x148, 0, false);
        if (placeable != nullptr)
            placeable = TESObjectACTI_ctor(placeable);

        this->pPlaceableLODWater = placeable;
        TESForm_SetTemporary((struct TESForm*)placeable);
        this->pPlaceableLODWater->uiFlags |= 8u;
        this->pPlaceableLODWater->pWaterForm = this;
    }

    return this->pPlaceableLODWater;
}
}   // namespace ns_TESWaterForm_GetPlaceableLODWater
