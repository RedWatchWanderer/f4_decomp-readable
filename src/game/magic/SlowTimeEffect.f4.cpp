// Functions of game/magic/SlowTimeEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x140c83230
namespace ns_SlowTimeEffect_Instantiate {
extern __declspec(thread) uint32_t etMemContextS_2;

void ScriptEffect_ctor(void* effect, void* caster, void* spell, void* item);
extern unsigned char SlowTimeEffect_vftable[];
extern unsigned char SlowTimeEffect_vftable_2[];
extern char* BSTSingletonSDMBase_pinstanceS_26;
void* BSTEventSource_MenuOpenCloseEvent_RegisterSink(void* source, void* sink);

struct MenuSink {
    void* vtbl;
};

struct ActiveEffect {
    void* vtbl;
    uint8_t pad8[0xa0];
    MenuSink menuSink;
    uint32_t activeSound;
    uint8_t soundLevel;
    uint8_t soundLevel_hi;
    uint8_t padb6[0x2];
    uint32_t updateStatus;
    bool shouldBlockEffect;
};

struct ContextGuard {
    uint32_t saved;
    ContextGuard(uint32_t value) { saved = etMemContextS_2; etMemContextS_2 = value; }
    ~ContextGuard() { etMemContextS_2 = saved; }
};

ActiveEffect* SlowTimeEffect_Instantiate(void* apCaster, void* apSpell, void* apEffect)
{
    ContextGuard guard(0x5c);
    ActiveEffect* effect = (ActiveEffect*)MemoryManager::Instance().Allocate(0xc0, 0, false);
    if (effect) {
        ScriptEffect_ctor(effect, apCaster, apSpell, apEffect);
        effect->vtbl = SlowTimeEffect_vftable;
        MenuSink* sub = &effect->menuSink;
        sub->vtbl = SlowTimeEffect_vftable_2;
        effect->activeSound = 0xffffffff;
        effect->soundLevel = 0;
        effect->soundLevel_hi = 0;
        effect->updateStatus = 0;
        effect->shouldBlockEffect = false;
        BSTEventSource_MenuOpenCloseEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_26 + 0x18, sub);
    }
    return effect;
}
}   // namespace ns_SlowTimeEffect_Instantiate
