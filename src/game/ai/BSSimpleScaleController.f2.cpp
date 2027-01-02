// Functions of game/ai/BSSimpleScaleController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x140e91af0  game/ai/BSSimpleScaleController.cpp:43
extern float fCellAppTime;  // the current game time

// src: reasoned layout. The object whose scale is driven (the scale at +0x6C, NiAVObject's local scale).
struct ScaledObject {
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    float unk20;
    float unk24;
    float unk28;
    float unk2C;
    float unk30;
    float unk34;
    float unk38;
    float unk3C;
    float unk40;
    float unk44;
    float unk48;
    float unk4C;
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    float m_kLocal_m_Translate_x;
    float m_kLocal_m_Translate_y;
    float m_kLocal_m_Translate_z;
    float m_kLocal_m_fScale;  // 6C
};

// src: RTTI (.?AVBSSimpleScaleController@@); fields from this function
class NiTimeController;
class BSSimpleScaleController {
public:
    virtual ~BSSimpleScaleController();

    void* unk08;
    void* unk10;
    void* unk18;
    float m_fHiKeyTime;
    float startTime;       // 24
    float m_fLastTime;      // 28
    float m_fWeightedLastTime;
    void* unk30;
    ScaledObject* target;  // 38
    NiTimeController* m_spNext_m_pObject;
    float startScale;      // 48
    float endScale;        // 4C
    float endTime;         // 50
};

// src: RTTI (slot 42 of BSSimpleScaleController's vtable) and a reasoned name. Until its end time, scales the target
// linearly from the start scale to the end scale.
void Update(BSSimpleScaleController* controller)
{
    ScaledObject* ptarget = controller->target;
    controller->m_fLastTime = fCellAppTime;
    if (!ptarget) {
        return;
    }
    float now = fCellAppTime;
    if (now > controller->endTime) {
        return;
    }
    if (controller->endTime == controller->startTime) {
        ptarget->m_kLocal_m_fScale = fabsf(controller->endScale);
    } else {
        float t = (now - controller->startTime) / (controller->endTime - controller->startTime);
        ptarget->m_kLocal_m_fScale = fabsf(t * (controller->endScale - controller->startScale) + controller->startScale);
    }
}
