// Functions of bsmain/BSPSysStripUpdateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x141cfd730
namespace ns_BSPSysStripUpdateModifier_IsEqual {
// src: PC_PDB_2019 0x141cfd730
// Strip-update particle modifier equality: the base modifier comparison must
// pass, then the update delta times must be equal.

class NiPSysModifier : public NiObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    char pad10[0x20];            // 0x10 .. 0x30
};

class BSPSysStripUpdateModifier : public NiPSysModifier
{
public:
    virtual bool IsEqual(NiObject* pkObject);
    float fUpdateDeltaTime;      // 0x30
};

bool BSPSysStripUpdateModifier::IsEqual(NiObject* pkObject)
{
    BSPSysStripUpdateModifier* pkOther = static_cast<BSPSysStripUpdateModifier*>(pkObject);
    return NiPSysModifier::IsEqual(pkObject) && pkOther->fUpdateDeltaTime == fUpdateDeltaTime;
}
}   // namespace ns_BSPSysStripUpdateModifier_IsEqual
