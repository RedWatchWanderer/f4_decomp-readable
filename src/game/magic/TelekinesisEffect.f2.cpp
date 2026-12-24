// Functions of game/magic/TelekinesisEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x140c89a80
namespace ns_TelekinesisEffect_AdjustMoveVelocity {
extern float fMagicTelekinesisThrowMax_uValue_str;
extern float fMagicTelekinesisThrowAccelerate_uValue_str;
extern float fMagicTelekinesisMoveBase_uValue_str;
extern float fMagicTelekinesisMoveAccelerate_uValue_str;
extern float fMagicTelekinesisMoveMax_uValue_str;

struct State
{
    char pad00[0x98];
    float value;        // 0x98
    float level;        // 0x9c
    char padA0[4];
    uint32_t state;     // 0xa4
    bool active;        // 0xa8

    void TelekinesisEffect_AdjustMoveVelocity(float dt);
};

void State::TelekinesisEffect_AdjustMoveVelocity(float dt)
{
    switch (state) {
    case 0:
        if (value < fMagicTelekinesisMoveBase_uValue_str)
            value = fMagicTelekinesisMoveBase_uValue_str;
        value = fMagicTelekinesisMoveAccelerate_uValue_str * dt + value;
        if (value > fMagicTelekinesisMoveMax_uValue_str)
            value = fMagicTelekinesisMoveMax_uValue_str;
        break;
    case 1: {
        value = 0.0f;
        if (level < fMagicTelekinesisThrowMax_uValue_str) {
            level = fMagicTelekinesisThrowAccelerate_uValue_str * dt + level;
            if (!active)
                active = level > 0.0f;
        }
        break;
    }
    }
}
}   // namespace ns_TelekinesisEffect_AdjustMoveVelocity

// @f4 0x140c89b30
namespace ns_TelekinesisEffect_CheckCastFunction {
extern "C" void* TESObjectREFR_pPlayerRefr;
extern "C" void* pPlayer_2;
extern "C" int uiTelekinesisNoRecastReason;
extern "C" int TelekinesisEffect_GetNoRecastString();
extern "C" int MagicSystem_RegisterNoCastReason(void* fn);

struct Cls {
    uint8_t unk00[0x40];
    float unk40;
};

extern "C" bool TelekinesisEffect_CheckCastFunction(Cls* self, uint32_t a2, uint32_t a3, int* out)
{
    if (self == nullptr) {
        return false;
    }
    if (self->unk40 != 0.0f) {
        return true;
    }
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rax = reinterpret_cast<void*(*)(Cls*)>(vtbl[0xd])(self);
    if (rax == nullptr) {
        return false;
    }
    if (rax == TESObjectREFR_pPlayerRefr) {
        void* p = pPlayer_2;
        if (*reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(p) + 0xb48) == 0) {
            return true;
        }
    }
    int eax = uiTelekinesisNoRecastReason;
    if (eax == -1) {
        eax = MagicSystem_RegisterNoCastReason(reinterpret_cast<void*>(&TelekinesisEffect_GetNoRecastString));
        uiTelekinesisNoRecastReason = eax;
    }
    *out = eax;
    return false;
}
}   // namespace ns_TelekinesisEffect_CheckCastFunction

// @f4 0x140c8a230
namespace ns_MagicCaster_GetIsReRelease {
struct Object
{
    bool MagicCaster_GetIsReRelease() const;

    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Whether the value is non-zero.
bool Object::MagicCaster_GetIsReRelease() const
{
    return value != 0.0f;
}
}   // namespace ns_MagicCaster_GetIsReRelease
