// Functions of gamebryo/corelibs/nimain/NiFloatExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141bd1440
namespace ns_NiFloatExtraData_IsEqual {
// Whether another object holds the same value (no object: no).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (NiObject)
// src: RTTI (NiExtraData); name after CommonLibF4 NiExtraData.h
// src: RTTI (NiFloatExtraData); the field as the NIF format names it (src: nif.xml (NifTools), Float Data).
class NiFloatExtraData : public NiExtraData
{
public:
    bool NiFloatExtraData_IsEqual(NiObject* object);

    float floatData;   // 018
};

bool NiFloatExtraData::NiFloatExtraData_IsEqual(NiObject* object)
{
    if (!object)
        return false;
    if (floatData != static_cast<NiFloatExtraData*>(object)->floatData)
        return false;
    return true;
}
}   // namespace ns_NiFloatExtraData_IsEqual
