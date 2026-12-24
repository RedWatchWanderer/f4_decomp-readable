// Functions of game/magic/MagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c6a020
namespace ns_bhkPickData_SetStartDirectionLen {
extern float fBS2HkScaleSC_MagicCaster; // fBS2HkScaleSC

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir;
		dir.setXYZ_W(direction, fraction);
		dir.zeroIfTrue(dir.equalZero());
		hkVector4f invDir;
		invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
		int mask = dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>();
		invDir.setInt24W(mask);
		m_direction = dir;
		m_invDirection = invDir;
	}

	__forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
	{
		setDirection(direction, fraction);
		m_origin = origin;
	}
};

class hknpRayCastQuery
{
public:
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	hkcdRay m_ray;
};

class bhkPickData
{
public:
	hknpRayCastQuery npCastQuery;

	void SetStartDirectionLen(NiPoint3 const& arStart, NiPoint3 const& arDir, float afLen);
};

// src: PC_PDB_2019 0x140c6a020
void bhkPickData::SetStartDirectionLen(NiPoint3 const& arStart, NiPoint3 const& arDir, float afLen)
{
	hkVector4f dir;
	dir.m_quad.m128_f32[0] = arDir.x;
	dir.m_quad.m128_f32[1] = arDir.y;
	dir.m_quad.m128_f32[2] = arDir.z;
	dir.m_quad.m128_f32[3] = 0.0f;

	hkVector4f start;
	start.m_quad.m128_f32[0] = arStart.x * fBS2HkScaleSC_MagicCaster;
	start.m_quad.m128_f32[1] = arStart.y * fBS2HkScaleSC_MagicCaster;
	start.m_quad.m128_f32[2] = arStart.z * fBS2HkScaleSC_MagicCaster;
	start.m_quad.m128_f32[3] = 0.0f;

	hkSimdFloat32 len;
	len.m_real = _mm_set1_ps(afLen * fBS2HkScaleSC_MagicCaster);
	npCastQuery.m_ray.setOriginDirection(start, dir, len);
}
}   // namespace ns_bhkPickData_SetStartDirectionLen

// @f4 0x140c6a130
namespace ns_MagicItem_UsesFixedCastDuration {
struct VirtualObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual float unknown368();
};

bool MagicItem_UsesFixedCastDuration(VirtualObject* object, float* result)
{
    float value = object->unknown368();
    if (result != NULL)
        *result = value;
    return value > 0.0f;
}
}   // namespace ns_MagicItem_UsesFixedCastDuration
