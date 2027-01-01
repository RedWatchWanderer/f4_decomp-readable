// Functions of Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkbContext.h"
#include "types/hkbSymbolIdMap.h"

// @f4 0x141f72790  Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier.cpp:80
struct Object;

struct Object
{
	char pad00[0x58];
	float m_alarmTimeSecondsMin;
	float m_alarmTimeSecondsMax;
	unsigned int m_alarmEvent_m_id;
};

void hkStringPtr_operator_assign_char(unsigned __int64, void*, float);

unsigned char BSRandomAlarmModifier_isValid(Object* apThis, void*, unsigned __int64 arErrorString)
{
	float f582 = apThis->m_alarmTimeSecondsMin;
	if (f582 < 0.0f)
	{
	hkStringPtr_operator_assign_char(arErrorString, "m_alarmTimeSecondsMin must be greater than or equal to zero.", 0.0f);
	return 0;
	}
	float f5c2 = apThis->m_alarmTimeSecondsMax;
	if (f5c2 < 0.0f)
	{
	hkStringPtr_operator_assign_char(arErrorString, "m_alarmTimeSecondsMax must be greater than or equal to zero.", 0.0f);
	return 0;
	}
	if (f582 > f5c2)
	{
	hkStringPtr_operator_assign_char(arErrorString, "m_alarmTimeSecondsMin must be less than or equal to m_alarmTimeSecondsMax.", 0.0f);
	return 0;
	}
	if (apThis->m_alarmEvent_m_id == 0xffffffff)
	{
	hkStringPtr_operator_assign_char(arErrorString, "Event to send must be valid.", 0.0f);
	return 0;
	}
	return 1;
}

// @f4 0x141f72820  Havok/behavior/custom/modifier/bsrandomalarm/BSRandomAlarmModifier.cpp:100
class BSRandomAlarmModifier;
class BSRandomAlarmModifier {
public:
    virtual void update(hkbContext const & context, float timestep);
protected:
    float ChooseNewRandomNumber(hkbContext const &);
};

void hkQueue_hkbEvent_enqueue(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x141f72820
void BSRandomAlarmModifier::update(hkbContext const & context, float timestep)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)&context;
    int alarmEventId;
    int64_t *v2;
    uint64_t external;
    uint8_t *this_00;
    float v4;
    struct { int f0 [2]; uint64_t f1; uint8_t *f2; } m_s38;

    v4 = *(float *)(self + 0x74) - timestep;
    if ((0.0f <= v4) || (*(float *)(self + 0x74) < 0.0f)) {
        *(float *)(self + 0x74) = v4;
        return;
    }
    alarmEventId = *(int *)(self + 0x60);
    if (alarmEventId != -1) {
        this_00 = *(uint8_t **)(a1 + 0x20);
        v2 = *(int64_t **)(*(int64_t *)(a1 + 0x10) + 0xf0);
        if (this_00 == (uint8_t *)0x0) {
            this_00 = *(uint8_t **)(*(int64_t *)a1 + 0xb8);
        }
        m_s38.f1 = *(uint64_t *)(self + 0x68);
        m_s38.f0[0] = alarmEventId;
        m_s38.f2 = self;
        if (v2 != (int64_t *)0x0) {
            external = ((hkbSymbolIdMap *)v2)->getExternal(alarmEventId);
            m_s38.f0[0] = (int)external;
        }
        hkQueue_hkbEvent_enqueue(this_00,(uint8_t *)m_s38.f0);
    }
    if (self[0x70] != (uint8_t)0x0) {
        v4 = ((BSRandomAlarmModifier *)(self))->ChooseNewRandomNumber(*(hkbContext const *)(a1));
        *(float *)(self + 0x74) = v4;
        return;
    }
    *(float *)(self + 0x74) = v4;
    return;
}
