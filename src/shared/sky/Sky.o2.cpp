// Functions of shared/sky/Sky in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <string.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/OwnerStandIn.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "types/Sky.h"

// @f4 0x14064bd30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_Sky_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Sky_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_Sky_lambda_3917b636_operator_call

// @f4 0x14064bd80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Sky_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool Sky_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_Sky_lambda_4b841932_operator_call

// @f4 0x14064bdf0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* bres;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int Sky_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->bres;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x14064be50  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* bres;
    Checker* __this;
};

// Folds the checker's answer for the item into the result; always continues.
int Sky_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->bres &= state->__this->Check(item);
    return 1;
}

// @f4 0x14064bec0  shared/sky/Sky.cpp:206
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct Cls {
    uint8_t unk00[0x1c];
    uint32_t uiData;
};

extern "C" bool SkySound_HandleCheckTime(Cls* self, uint32_t aiInterval)
{
    unsigned long long tick = GetTickCount64();
    uint32_t r9d = self->uiData;
    uint32_t uiWhen = r9d & 0x7FFFFFFFU;
    if ((uint32_t)tick > uiWhen) {
        uint32_t eax = (uint32_t)tick + aiInterval;
        eax ^= r9d;
        eax &= 0x7FFFFFFFU;
        eax ^= r9d;
        self->uiData = eax;
        return true;
    }
    return false;
}

// @f4 0x14064d240  shared/sky/Sky.cpp:551
// One 0xE4-byte block.  src: reasoned name
struct BlockE4
{
    char pad0[0xE4];
};

// One 0x20-byte block.  src: reasoned name
struct Block20
{
    char pad0[0x20];
};

// The table the 0x48-byte block is reset from.  src: reasoned name
struct Block48
{
    char pad0[0x48];
};

// A four-float value.  src: reasoned name
struct Vector4
{
    float m_fValue[4];
};

// The object being initialised.  src: reasoned name
struct InitObject
{
    char pad0[0x38];
    float fLightingTransition;        // +0x38
    char pad3C[0xA8 - 0x3C];
    BlockE4 SkyColor;         // +0xA8
    BlockE4 PrevSkyColorA;        // +0x18C
    Block48 PrevDirAmbColorsA;      // +0x270
    Vector4 PrevSpecTintFres;          // +0x2B8
    void* pPrevImageSpace;            // +0x2C8
    Block20 fPrevFogDistancesA;        // +0x2D0
    float fPrevFogHeight;              // +0x2F0
    float fPrevFogPower;              // +0x2F4
    float fPrevFogClamp;              // +0x2F8
    float fPrevFogHighDensityScale;              // +0x2FC
    char pad300[0x328 - 0x300];
    Block20 fFogDistances;        // +0x328
    float fFogHeight;              // +0x348
    float fFogPower;              // +0x34C
    float fFogClamp;              // +0x350
    float fFogHighDensityScale;              // +0x354
    char pad358[0x394 - 0x358];
    unsigned int uiFlags;    // +0x394
};

// The global data handler.  src: reasoned name
extern "C" void* tes;

// The 16-byte default vector.  src: data in the executable
extern "C" __m128 BSShaderManager_St_AmbientSpecular_r;

// Returns the player/actor holder from the handler.  src: reasoned name
extern "C" void* TES_GetCurrentCell(void* aHandler);

// Returns the value behind a holder.  src: reasoned name
extern "C" void* TESObjectCELL_GetImageSpace(void* aHolder);

// Resets the 0x48-byte block.  src: reasoned name
extern "C" void BSShaderManager_GetDirectionalAmbientColors(void* aBlock, bool aReset);

// Initialises the object from its template.
// src: reasoned name
void Sky_StartSkyBlend(InitObject* self)
{
    memcpy_s(&self->PrevSkyColorA, sizeof(self->PrevSkyColorA), &self->SkyColor, sizeof(self->SkyColor));

    void* value = TES_GetCurrentCell(tes);
    if (value != NULL)
        value = TESObjectCELL_GetImageSpace(TES_GetCurrentCell(tes));
    self->pPrevImageSpace = value;

    BSShaderManager_GetDirectionalAmbientColors(&self->PrevDirAmbColorsA, true);

    self->PrevSpecTintFres = *(const Vector4*)&BSShaderManager_St_AmbientSpecular_r;

    memcpy_s(&self->fPrevFogDistancesA, sizeof(self->fPrevFogDistancesA), &self->fFogDistances, sizeof(self->fFogDistances));

    self->fPrevFogHeight = self->fFogHeight;
    self->fPrevFogPower = self->fFogPower;
    self->fPrevFogClamp = self->fFogClamp;
    self->fPrevFogHighDensityScale = self->fFogHighDensityScale;
    self->fLightingTransition = 1.0e-5f;
    self->uiFlags |= 0x800000;
}

// @f4 0x14064d540  shared/sky/Sky.cpp:3416
// src: PDB 1.10.155 name Sky::SetFastTravel; description (ours): sets or clears one field bit according to the requested state.
void Sky_SetFastTravel(uint32_t* fields, bool abOn) {
    if (abOn) {
        reinterpret_cast<Sky*>(fields)->uiFlags |= 0x10;
    } else {
        reinterpret_cast<Sky*>(fields)->uiFlags &= ~0x10;
    }
}
