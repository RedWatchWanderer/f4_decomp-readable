#include "f4_common.h"

class ActiveEffect;
class EffectSetting;
uint32_t LightEffect_AttachBestLightVisitor_operator_call(uint8_t *self, uint8_t *a1);
class ActiveEffect {
public:
    ::EffectSetting * QEffectSetting() const;
    float GetMagnitude() const;
};

extern uint8_t ActiveEffect_RTTI_Type_Descriptor;
extern uint8_t LightEffect_RTTI_Type_Descriptor;

void LightEffect_DetachLight(uint8_t *);
uint64_t RTDynamicCast(int64_t, uint64_t, uint8_t * *, uint8_t * *, uint32_t);

inline bool bit_0x12(uint32_t f) { return (f >> 0x12) & 1; }

uint32_t LightEffect_AttachBestLightVisitor_operator_call(uint8_t *self, uint8_t *a1)
{
    uint8_t *v1;
    uint8_t *this_00;
    float v2;
    float v3;

    if (*(uint8_t **)a1 != (uint8_t *)0x0) {
        v1 = ((uint8_t *)(((::ActiveEffect *)(*(uint8_t **)a1))->QEffectSetting()));
        if ((*(int *)(v1 + 0xd0) == 0xc) && (!bit_0x12(*(uint32_t *)(*(int64_t *)a1 + 0x84)))) {
            this_00 = (uint8_t *) RTDynamicCast(*(int64_t *)a1,0,(uint8_t **)(&ActiveEffect_RTTI_Type_Descriptor), (uint8_t **)(&LightEffect_RTTI_Type_Descriptor),0);
            if (*(uint8_t **)(self + 8) != (uint8_t *)0x0) {
                v2 = ((::ActiveEffect *)(*(uint8_t **)(self + 8)))->GetMagnitude();
                v3 = ((::ActiveEffect *)(this_00))->GetMagnitude();
                if (v3 <= v2) {
                    LightEffect_DetachLight((uint8_t *)this_00);
                    return 1;
                }
            }
            if (*(uint8_t **)(self + 8) != (uint8_t *)0x0) {
                LightEffect_DetachLight(*(uint8_t **)(self + 8));
            }
            *(uint8_t **)(self + 8) = this_00;
        }
    }
    return 1;
}
