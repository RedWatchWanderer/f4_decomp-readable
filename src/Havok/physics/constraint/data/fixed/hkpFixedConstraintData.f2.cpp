// Functions of Havok/physics/constraint/data/fixed/hkpFixedConstraintData in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14192b750
namespace ns_hkpFixedConstraintData_setMaximumLinearImpulse {
// addr: 0x14192b750
// src: reasoned
// hkpFixedConstraintData::setMaximumLinearImpulse

extern "C" float real_7f7fffee;

class hkpConstraintData
{
public:
    virtual ~hkpConstraintData();

private:
    unsigned char m_state[0x18];    // 0x08, state of the base constraint data
};

class hkpFixedConstraintData_14192b750 : public hkpConstraintData
{
public:
    struct Atoms
    {
        unsigned char m_state[0x94];        // 0x00
        float m_maximumLinearImpulse;       // 0x94
        unsigned char m_gap[0x0D];          // 0x98
        bool m_limitValid;                  // 0xA5
    };

    virtual void reservedSlot();
    virtual void setMaximumLinearImpulse(float maxLinearImpulse);

    Atoms m_atoms;                // 0x20
};

void hkpFixedConstraintData_setMaximumLinearImpulse(hkpFixedConstraintData_14192b750* self, float maxLinearImpulse)
{
    self->m_atoms.m_maximumLinearImpulse = maxLinearImpulse;
    self->m_atoms.m_limitValid = 3.40282e38f > maxLinearImpulse;
}
}   // namespace ns_hkpFixedConstraintData_setMaximumLinearImpulse

// @f4 0x14192b870
namespace ns_hkpFixedConstraintData_getRuntimeInfo {
extern float real_7f7fffee;

struct Object
{
    uint8_t unk00[0xc8];
    float value;
};

struct Result
{
    uint32_t unk00;
    uint32_t unk04;
};

void hkpFixedConstraintData_getRuntimeInfo(Object* object, bool flag, Result* result)
{
    if (!flag && real_7f7fffee == object->value)
    {
        result->unk00 = 0;
        result->unk04 = 0;
        return;
    }

    result->unk04 = 6;
    result->unk00 = 0x30;
}
}   // namespace ns_hkpFixedConstraintData_getRuntimeInfo
