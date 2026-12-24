// Functions of game/ai/ViewCaster in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1409e0530
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_ViewCaster_TargetPositionIsWithinCommandCone {
#define NIPOINT3COPY_SPECIAL_MEMBERS
namespace ni {
	inline float NiAbs(float fVal) {
		return fVal < 0.0f ? -fVal : fVal;
	}
}

// src: PC_PDB_2019 0x1409e0530

class Actor {
public:
	float GetLooking() const;
};

class PlayerCharacter : public Actor {
};

struct PlayerCamera {
	unsigned char pad0[0x194];
	float fYaw;
};

class CombatUtilities {
public:
	static NiPoint3 GetAngleToProjectedPoint(NiPoint3, NiPoint3);
};

class ViewCaster {
public:
	bool TargetPositionIsWithinCommandCone(const NiPoint3& arCameraPos, const NiPoint3& arTargetPosition);
};

extern PlayerCharacter* pPlayer_2;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;
extern float real_40490fdb;
extern float real_c0490fdb;
extern const float TWOPI_ViewCaster;
extern const float fTeammateCommandMenuDegrees_uValue_str;
extern float DEG_1_ViewCaster;

bool ViewCaster_TargetPositionIsWithinCommandCone(ViewCaster*, const NiPoint3& arCameraPos, const NiPoint3& arTargetPosition) {
	NiPoint3 rot = CombatUtilities::GetAngleToProjectedPoint(arCameraPos, arTargetPosition);
	float fLooking = pPlayer_2->GetLooking();
	rot.x -= fLooking;
	rot.z -= BSTSingletonSDMBase_pinstanceS_6->fYaw;
	if (rot.z > real_40490fdb)
		rot.z -= TWOPI_ViewCaster;
	else if (rot.z >= real_c0490fdb) {
	} else {
		rot.z += TWOPI_ViewCaster;
	}
	float fConeAngle = DEG_1_ViewCaster * fTeammateCommandMenuDegrees_uValue_str;
	rot.x = ni::NiAbs(rot.x);
	rot.z = ni::NiAbs(rot.z);
	return !(rot.x > fConeAngle) && !(rot.z > fConeAngle);
}
}   // namespace ns_ViewCaster_TargetPositionIsWithinCommandCone
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
