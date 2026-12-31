#include "f4_common.h"
#include "NiPoint3.h"

extern const float DEG_90_CombatUtilities;

class CombatUtilities {
public:
    static float CalculateMovementAngle(const NiPoint3& origin, const NiPoint3& from, const NiPoint3& to);
    static bool CheckMovementAngle(float angle, float maxAngle);
    static bool CheckMovementAngle(const NiPoint3& arLocation, const NiPoint3& arDestination,
                                   const NiPoint3& arReferenceLocation, float afMaxAngle);
};

// src: PC_PDB_2019 0x1410b8720
bool CombatUtilities::CheckMovementAngle(const NiPoint3& arLocation, const NiPoint3& arDestination,
                                        const NiPoint3& arReferenceLocation, float afMaxAngle) {
    return CheckMovementAngle(CalculateMovementAngle(arLocation, arDestination, arReferenceLocation), afMaxAngle);
}

inline bool CombatUtilities::CheckMovementAngle(float angle, float maxAngle) {
    bool isWithinAngle;
    if (!(angle > DEG_90_CombatUtilities))
        isWithinAngle = maxAngle > angle;
    else
        isWithinAngle = angle > 3.14159265358979323846f - maxAngle;
    return isWithinAngle;
}
