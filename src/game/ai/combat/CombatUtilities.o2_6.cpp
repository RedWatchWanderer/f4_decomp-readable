// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1410b8840
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_CheckLocationSide {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class CombatUtilities
{
public:
    static bool CheckLocationSide(NiPoint3 const& arStartLocation, NiPoint3 const& arVector, NiPoint3 const& arLocation);
};

extern NiPoint3 NiPoint3_UNIT_Z;

// src: PC_PDB_2019 0x1410b8840
bool CombatUtilities::CheckLocationSide(NiPoint3 const& arStartLocation, NiPoint3 const& arVector, NiPoint3 const& arLocation)
{
    NiPoint3 diff = arLocation - arStartLocation;
    NiPoint3 side = NiPoint3(
        arVector.y * NiPoint3_UNIT_Z.z - arVector.z * NiPoint3_UNIT_Z.y,
        arVector.z * NiPoint3_UNIT_Z.x - arVector.x * NiPoint3_UNIT_Z.z,
        arVector.x * NiPoint3_UNIT_Z.y - arVector.y * NiPoint3_UNIT_Z.x
    );
    return (diff.x * side.x + diff.y * side.y + diff.z * side.z) > 0.0f;
}
}   // namespace ns_CombatUtilities_CheckLocationSide
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
