// Functions of game/interface/hud/HUDComponentBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140a22b10
namespace ns_HUDComponentBase_UpdateDisplayObject {
extern float appTimer_fRealTimeDelta;
extern float real_3f800000;
extern float real_bf800000;
extern float real_42c80000;

struct StateObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual bool unk38();

    uint8_t unk08Bytes[0xe0];
    float factor;
    uint32_t state;
};

struct Solver
{
    uint8_t unk00[0x1d0];
};

void BSGFxDisplayObjectScopedUpdate_ctor(Solver* solver, StateObject* object);
float BSGFxDisplayObjectScopedUpdate_ModifyAlpha(Solver* solver, float value);
void BSGFxDisplayObjectScopedUpdate_dtor(Solver* solver);

void HUDComponentBase_UpdateDisplayObject(StateObject* object)
{
    uint32_t state = object->state;
    if (state - 2 <= 1)
    {
        Solver solver;
        float base = appTimer_fRealTimeDelta * object->factor;
        bool increasing = (state == 2);
        float signedValue = (increasing ? real_3f800000 : real_bf800000) * base;
        BSGFxDisplayObjectScopedUpdate_ctor(&solver, object);
        float result = BSGFxDisplayObjectScopedUpdate_ModifyAlpha(&solver, signedValue);
        if (signedValue > 0.0f ? result == real_42c80000 : result == 0.0f)
            object->state = increasing ? 0 : 1;
        BSGFxDisplayObjectScopedUpdate_dtor(&solver);
    }
    if (object->unk38())
    {
        if (object->state != 0)
            object->state = 2;
    }
    else
    {
        if (object->state != 1)
            object->state = 3;
    }
}
}   // namespace ns_HUDComponentBase_UpdateDisplayObject
