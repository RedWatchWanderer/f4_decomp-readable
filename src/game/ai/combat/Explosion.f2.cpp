// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140fafd30
namespace ns_Explosion_AttachLight {
extern "C" float appTimer_fDelta;
extern "C" float fHitEffectThresholdMod_uValue_str;
extern "C" void* TESObjectLIGH_GenDynamic(void* a, void* b, void* c, int d, uint8_t e, uint8_t f, void* g, float h, uint8_t i);

struct Cls {
    uint8_t unk00[0xe0];
    uint8_t* unk_e0;
    uint8_t unk_e8[0x4a0];
    void* unk_588;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void Explosion_AttachLight(Cls* self)
{
    if (appTimer_fDelta < fHitEffectThresholdMod_uValue_str) {
        void** vtbl = *reinterpret_cast<void***>(self);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
        if (r != nullptr) {
            uint8_t* p = self->unk_e0;
            void* rdi = *reinterpret_cast<void**>(p + 0xd8);
            if (rdi != nullptr) {
                void** vtbl2 = *reinterpret_cast<void***>(self);
                void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x8c])(self);
                void* rax = TESObjectLIGH_GenDynamic(rdi, self, r2, 0, 1, 0, nullptr, 0.0f, 0);
                void* rcx = self->unk_588;
                if (rcx != rax) {
                    if (rax != nullptr) {
                        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
                    }
                    self->unk_588 = rax;
                    if (rcx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                            void** vtbl3 = *reinterpret_cast<void***>(rcx);
                            reinterpret_cast<void(*)(void*)>(vtbl3[1])(rcx);
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_Explosion_AttachLight
