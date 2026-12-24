// Functions of gamebryo/corelibs/nianimation/NiQuaternionInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include <DirectXMath.h>
#include <stdint.h>

// @f4 0x141c44010
namespace ns_NiQuaternionInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void NiQuaternionInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_NiQuaternionInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c44020
namespace ns_NiQuaternionInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void NiQuaternionInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_NiQuaternionInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c44030
namespace ns_NiQuaternionInterpolator_Update_float_NiObjectNET_NiPoint3 {
// src: PC_PDB_2019 0x141c44030
class NiObjectNET;

class NiInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue);
};

// The base Update overloads share one implementation.
extern bool NiInterpolator_Update_float_NiObjectNET_NiPoint3(NiInterpolator* interpolator, float fTime, NiObjectNET* pkInterpTarget, bool& bValue);

class NiKeyBasedInterpolator : public NiInterpolator
{
};

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue) override;
};

// src: PC_PDB_2019 0x141c44030
bool NiQuaternionInterpolator::Update(float fTime, NiObjectNET* pkInterpTarget, bool& bValue)
{
    return NiInterpolator_Update_float_NiObjectNET_NiPoint3(this, fTime, pkInterpTarget, bValue);
}
}   // namespace ns_NiQuaternionInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c44040
namespace ns_NiQuaternionInterpolator_Update_float_NiObjectNET_NiQuatTransform {
void NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();

void NiQuaternionInterpolator_Update_float_NiObjectNET_NiQuatTransform(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuatTransform();
    return;
}
}   // namespace ns_NiQuaternionInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c44050
namespace ns_NiQuaternionInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void NiQuaternionInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_NiQuaternionInterpolator_Update_float_NiObjectNET_bool
