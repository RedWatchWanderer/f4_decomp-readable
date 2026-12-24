// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <limits.h>
#include <type_traits>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409ac520
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_AABB_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_AABB_Sphere_6

// @f4 0x1409ac530
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_4 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x10 in the target).
struct QueryTarget70Part
{
	int m_unk00;  // 10 in the target
	int m_unk04;  // 14 in the target
	int m_unk08;  // 18 in the target
	int m_unk0C;  // 1C in the target
	int m_unk10;  // 20 in the target
	int m_unk14;  // 24 in the target
	int m_unk18;  // 28 in the target
	int m_unk1C;  // 2C in the target
	int m_unk20;  // 30 in the target
	int m_unk24;  // 34 in the target
	int m_unk28;  // 38 in the target
	int m_unk2C;  // 3C in the target
	int m_unk30;  // 40 in the target
	int m_unk34;  // 44 in the target
	int m_unk38;  // 48 in the target
	int m_unk3C;  // 4C in the target
	int m_unk40;  // 50 in the target
	int m_unk44;  // 54 in the target
	int m_unk48;  // 58 in the target
	int m_unk4C;  // 5C in the target
	int m_unk50;  // 60 in the target
	int m_unk54;  // 64 in the target
	int m_unk58;  // 68 in the target
	int m_unk5C;  // 6C in the target
};

// The target: flag bits at +3, the part at +0x10, its position at +0x70.
struct QueryTarget70
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	QueryTarget70Part m_part;  // 10
	NiPoint3 m_position;     // 70

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_6(QueryShape* a_shape, QueryTarget70Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_4(QueryShape* a_shape, QueryTarget70* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_4.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_4(QueryShape* a_shape, QueryTarget70* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_6(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_4(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_4

// @f4 0x1409ac640
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_4 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget30Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x30.
struct QueryTarget30
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget30Part m_part;  // 04
	NiPoint3 m_position;     // 30

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_5(QueryShape* a_shape, QueryTarget30Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_4(QueryShape* a_shape, QueryTarget30* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_4.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_4(QueryShape* a_shape, QueryTarget30* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_5(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_4(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_4

// @f4 0x1409ac750
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_5 {
#define NIPOINT3_SPECIAL_MEMBERS

extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// src: PC_PDB_2019 0x1409ac750
template <class Storage>
class CombatFlagsT
{
public:
    typedef typename std::make_unsigned<Storage>::type Mask;

    bool Test(unsigned int index) const
    {
        Storage bits;
        memcpy(&bits, this, sizeof(bits));
        return ((static_cast<unsigned int>(bits) >> index) & 1) != 0;
    }

    CombatFlagsT() : firstBit(0), secondBit(0), remainingBits(0) {}

    void SetSecondBit(bool enabled)
    {
        secondBit = enabled;
    }

    // src: reasoned from the packed second flag and the surrounding mask bits
    Mask firstBit : 1;
    Mask secondBit : 1;
    Mask remainingBits : sizeof(Storage) * CHAR_BIT - 2;
};

namespace CombatMathUtilities
{
// src: reasoned from the condition for combining two sweep displacements
enum { kCombineSweepBit = 1 };

// src: PC_PDB_2019 0x1409ac750
class Shape
{
public:
    explicit Shape(unsigned char type) : usID(0), ucType(type), Flags() {}

    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

// src: reasoned from the aligned basis and two three-component bounds
class Box : public Shape
{
public:
    // Q14: Copy the bound coordinates individually.
    Box(const Box& box)
        : Shape(box),
          axisX(box.axisX), axisY(box.axisY), axisZ(box.axisZ),
          minimum(box.minimum.x, box.minimum.y, box.minimum.z),
          maximum(box.maximum.x, box.maximum.y, box.maximum.z)
    {}

    __m128 axisX;
    __m128 axisY;
    __m128 axisZ;
    NiPoint3 minimum;
    NiPoint3 maximum;
};

// src: reasoned from the embedded shape and sweep displacement
template <class BaseShape>
class SweptShape : public Shape
{
public:
    // Q14: Copy the sweep displacement by component.
    SweptShape(const BaseShape& shape, const NiPoint3& offset)
        : Shape(CombatMathUtilities_ShapeT_uiShapeType_Box_2), shape(shape), displacement(offset.x, offset.y, offset.z)
    {}

    BaseShape shape;
    NiPoint3 displacement;
};

// src: reasoned from the component-wise relative displacement
inline NiPoint3 operator-(const NiPoint3& first, const NiPoint3& second)
{
    return NiPoint3(first.x - second.x, first.y - second.y, first.z - second.z);
}

// src: PC_PDB_2019 0x1409ac750
// Q14: the general intersection test for any two shapes, reached when the sweeps cannot be combined.
bool CombatMathUtilities_CheckIntersection_SweptShape_Box_5(const Shape* first, const Shape* second);

// src: PC_PDB_2019 0x1409ac750
template <class FirstShape, class SecondShape>
struct CheckIntersectionDispatcher
{
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409ac750
template <>
bool CheckIntersectionDispatcher<SweptShape<Box>, SweptShape<SweptShape<Box> > >::CheckIntersection(
    const Shape& arShape1, const Shape& arShape2)
{
    const SweptShape<Box>& first = static_cast<const SweptShape<Box>&>(arShape1);
    const SweptShape<SweptShape<Box> >& second = static_cast<const SweptShape<SweptShape<Box> >&>(arShape2);
    if (first.Flags.Test(kCombineSweepBit) && second.Flags.Test(kCombineSweepBit)) {
        SweptShape<Box> relativeSweep(first.shape, first.displacement - second.displacement);
        relativeSweep.Flags.SetSecondBit(false);
        return CheckIntersectionDispatcher<SweptShape<Box>, SweptShape<Box> >::CheckIntersection(
            relativeSweep, second.shape);
    }

    return CombatMathUtilities_CheckIntersection_SweptShape_Box_5(&first, &second);
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_5
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409ac860
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_4 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget38Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x38.
struct QueryTarget38
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget38Part m_part;  // 04
	NiPoint3 m_position;     // 38

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_5(QueryShape* a_shape, QueryTarget38Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_4(QueryShape* a_shape, QueryTarget38* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_4.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_4(QueryShape* a_shape, QueryTarget38* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_5(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_4(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_4

// @f4 0x1409ac970
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_4 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget3CPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
	int m_unk30;  // 34 in the target
	int m_unk34;  // 38 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x3C.
struct QueryTarget3C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget3CPart m_part;  // 04
	NiPoint3 m_position;     // 3C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_5(QueryShape* a_shape, QueryTarget3CPart* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_4(QueryShape* a_shape, QueryTarget3C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_4.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_4(QueryShape* a_shape, QueryTarget3C* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_5(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_4(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_4

// @f4 0x1409aca80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_4 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget34Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
	int m_unk28;  // 2C in the target
	int m_unk2C;  // 30 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x34.
struct QueryTarget34
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget34Part m_part;  // 04
	NiPoint3 m_position;     // 34

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_5(QueryShape* a_shape, QueryTarget34Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_4(QueryShape* a_shape, QueryTarget34* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_4.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_4(QueryShape* a_shape, QueryTarget34* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_5(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_4(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_4

// @f4 0x1409acb90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_4 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget24Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x24.
struct QueryTarget24
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget24Part m_part;  // 04
	NiPoint3 m_position;     // 24

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_5(QueryShape* a_shape, QueryTarget24Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_4(QueryShape* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_4.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_4(QueryShape* a_shape, QueryTarget24* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_5(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_4(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_4

// @f4 0x1409acca0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_4 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget28Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x28.
struct QueryTarget28
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget28Part m_part;  // 04
	NiPoint3 m_position;     // 28

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_5(QueryShape* a_shape, QueryTarget28Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Sphere_2(QueryShape* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Sphere_2.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_4(QueryShape* a_shape, QueryTarget28* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_5(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Sphere_2(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_4

// @f4 0x1409acdb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_5 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTargetPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x20.
struct QueryTarget
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTargetPart m_part;  // 04
	NiPoint3 m_position;     // 20

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_6(QueryShape* a_shape, QueryTargetPart* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_5(QueryShape* a_shape, QueryTarget* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_5.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_5(QueryShape* a_shape, QueryTarget* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_6(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_5(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_5

// @f4 0x1409acec0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_5 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget28Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x28.
struct QueryTarget28
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget28Part m_part;  // 04
	NiPoint3 m_position;     // 28

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_6(QueryShape* a_shape, QueryTarget28Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_5(QueryShape* a_shape, QueryTarget28* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_5.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_5(QueryShape* a_shape, QueryTarget28* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_6(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_5(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_5

// @f4 0x1409acfd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_5 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget2CPart
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
	int m_unk20;  // 24 in the target
	int m_unk24;  // 28 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x2C.
struct QueryTarget2C
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget2CPart m_part;  // 04
	NiPoint3 m_position;     // 2C

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_6(QueryShape* a_shape, QueryTarget2CPart* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_5(QueryShape* a_shape, QueryTarget2C* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_5.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_5(QueryShape* a_shape, QueryTarget2C* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_6(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_5(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_5

// @f4 0x1409ad0e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_5 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget24Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
	int m_unk14;  // 18 in the target
	int m_unk18;  // 1C in the target
	int m_unk1C;  // 20 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x24.
struct QueryTarget24
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget24Part m_part;  // 04
	NiPoint3 m_position;     // 24

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_6(QueryShape* a_shape, QueryTarget24Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_5(QueryShape* a_shape, QueryTarget24* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_5.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_5(QueryShape* a_shape, QueryTarget24* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_6(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_5(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_5

// @f4 0x1409ad1f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_5 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget14Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x14.
struct QueryTarget14
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget14Part m_part;  // 04
	NiPoint3 m_position;     // 14

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_6(QueryShape* a_shape, QueryTarget14Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_5(QueryShape* a_shape, QueryTarget14* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_5.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_5(QueryShape* a_shape, QueryTarget14* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_6(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_5(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_5

// @f4 0x1409ad300
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_5 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A global setting byte that every new query shape takes as its flag.
extern unsigned char CombatMathUtilities_ShapeT_uiShapeType_Box_2;

// The flag bits of a query shape (bit 1: active).
struct QueryFlags
{
	union
	{
		char m_bits;
		struct
		{
			bool m_bit0 : 1;
			bool m_active : 1;
			bool m_bit2 : 1;
			bool m_bit3 : 1;
			bool m_bit4 : 1;
			bool m_bit5 : 1;
			bool m_bit6 : 1;
			bool m_bit7 : 1;
		};
	};

	QueryFlags()
	{
		m_bit0 = false;
		m_active = false;
		m_bit2 = false;
		m_bit3 = false;
		m_bit4 = false;
		m_bit5 = false;
		m_bit6 = false;
		m_bit7 = false;
	}

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// The header of a query shape: kind, a flag from the global setting and the flag bits (all clear when made).
struct QueryHeader
{
	unsigned short m_kind;  // 00
	unsigned char m_flag;   // 02
	QueryFlags m_flags;     // 03

	QueryHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_uiShapeType_Box_2), m_flags() {}
};

__declspec(align(16)) struct QueryShape : QueryHeader
{
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	int m_value10;           // 10
	int m_unk14;             // 14
	int m_unk18;             // 18
	int m_unk1C;             // 1C
	__m128 m_row20;          // 20
	__m128 m_row30;          // 30
	__m128 m_row40;          // 40
	float m_value50;         // 50
	float m_value54;         // 54
	float m_value58;         // 58
	float m_value5C;         // 5C
	float m_value60;         // 60
	float m_value64;         // 64
	int m_unk68;             // 68
	int m_unk6C;             // 6C
	NiPoint3 m_position;     // 70

	QueryShape(const QueryShape& a_source, const NiPoint3& a_position) :
		QueryHeader()
	{
		m_value10 = a_source.m_value10;
		m_row20 = a_source.m_row20;
		m_row30 = a_source.m_row30;
		m_row40 = a_source.m_row40;
		m_value50 = a_source.m_value50;
		m_value54 = a_source.m_value54;
		m_value58 = a_source.m_value58;
		m_value5C = a_source.m_value5C;
		m_value60 = a_source.m_value60;
		m_value64 = a_source.m_value64;
		m_position = a_position;
		m_flags.m_active = false;
	}
	bool IsActive() const { return m_flags.IsActive(); }
};

// The part of the target handed on to the query (at +0x4 in the target).
struct QueryTarget18Part
{
	int m_unk00;  // 04 in the target
	int m_unk04;  // 08 in the target
	int m_unk08;  // 0C in the target
	int m_unk0C;  // 10 in the target
	int m_unk10;  // 14 in the target
};

// The target: flag bits at +3, the part at +0x4, its position at +0x18.
struct QueryTarget18
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	QueryTarget18Part m_part;  // 04
	NiPoint3 m_position;     // 18

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere_2(QueryShape* a_shape, QueryTarget18Part* a_target, QueryShape* a_source);
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere_2(QueryShape* a_shape, QueryTarget18* a_target);

// When both are active, queries a copy of the shape placed relative to the target (kind 0, flag from the global
// setting, active bit cleared); otherwise falls back to CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere_2.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_5(QueryShape* a_shape, QueryTarget18* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		QueryShape local(*a_shape, a_shape->m_position - a_target->m_position);
		CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere_2(&local, &a_target->m_part, a_shape);
	}
	else
	{
		CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Box_Sphere_2(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_5

// @f4 0x1409ad410
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_AABB_6

// @f4 0x1409ad420
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_6

// @f4 0x1409ad430
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_Capsule_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Capsule_6

// @f4 0x1409ad440
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_Cone_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Cone_6

// @f4 0x1409ad450
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_HalfSpace_6

// @f4 0x1409ad460
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Box_Point_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Point_6

// @f4 0x1409ad470
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Box_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Box_Sphere_6

// @f4 0x1409ad480
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_4 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule_address; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone_2; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    float r = arC1.fRadius + arC2.fRadius;
    if (r * r >= distSq) return true;
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return CalculateDistanceSquared(arC1.Segment, arP2.Position) <= arC1.fRadius * arC1.fRadius;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return CalculateDistanceSquared(arC2.Segment, arP1.Position) <= arC2.fRadius * arC2.fRadius;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    float r = arS1.fRadius + arC2.fRadius;
    if (r * r >= distSq) return true;
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    Capsule cap(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius);
    return CheckIntersection<T1, Capsule>(arS1.mShape, cap);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    if (r * r >= distSq) return true;
    return false;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409ad480
template <>
bool CheckIntersectionDispatcher<SweptShape<Capsule>, SweptShape<Capsule> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Capsule>& s1 = static_cast<const SweptShape<Capsule>&>(arShape1);
    const SweptShape<Capsule>& s2 = static_cast<const SweptShape<Capsule>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Capsule> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Capsule>, Capsule>(rel, s2.mShape);
    }
    return CombatMathUtilities::CheckIntersection<SweptShape<Capsule>, SweptShape<Capsule> >(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_4

// @f4 0x1409ad5a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_4

// @f4 0x1409ad690
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_4

// @f4 0x1409ad780
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_4(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_5

// @f4 0x1409ad870
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_4

// @f4 0x1409ad960
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_4

// @f4 0x1409ada50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_4

// @f4 0x1409adb40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Sphere_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_4

// @f4 0x1409adc30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_5

// @f4 0x1409add20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_5

// @f4 0x1409ade10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_5

// @f4 0x1409adf00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule_address;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_5

// @f4 0x1409adff0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Capsule;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_5

// @f4 0x1409ae0e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_5 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator+(const NiPoint3& other) const {
        return NiPoint3(x + other.x, y + other.y, z + other.z);
    }

    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

struct LineSegment {
    NiPoint3 Start;
    NiPoint3 Delta;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd)
        : Start(arStart), Delta(arEnd - arStart), fLengthSquared(Delta.SqrLength()) {}
};

} // namespace CombatMathUtilities

float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const CombatMathUtilities::LineSegment& arSeg1, const CombatMathUtilities::LineSegment& arSeg2);

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usID;
    uint8_t ucType;
    int8_t Flags;

    Shape(uint8_t aucType) : usID(0), ucType(aucType), Flags(0) {}

    bool HasFlag(int aiFlag) const {
        return (static_cast<uint8_t>(static_cast<unsigned int>(static_cast<int>(Flags)) >> aiFlag) & 1) != 0;
    }
};

class Sphere : public Shape {
public:
    NiPoint3 Center;
    float fRadius;

    Sphere(const NiPoint3& arCenter, float afRadius)
        : Shape(0), Center(arCenter), fRadius(afRadius) {}
};

class Capsule : public Shape {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arStart, const NiPoint3& arEnd, float afRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arStart, arEnd), fRadius(afRadius) {}
};

template <class T>
class SweptShape : public Shape {
public:
    T InnerShape;
    NiPoint3 Velocity;

    SweptShape(const T& arShape, const NiPoint3& arVelocity)
        : Shape(CombatMathUtilities_ShapeT_uiShapeType_Capsule), InnerShape(arShape), Velocity(arVelocity) {}
};

template <class T1, class T2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
};

template <class T1, class T2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

inline bool CheckCapCapRev(const Capsule& arCap2, const Capsule& arCap1) {
    float fRadiusSum = arCap1.fRadius + arCap2.fRadius;
    float fDistSq = CombatMathUtilities_CalculateDistanceSquared_LineSegment(arCap1.Segment, arCap2.Segment);
    if (fDistSq <= fRadiusSum * fRadiusSum) {
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x1409ae0e0
template <>
bool CheckIntersectionDispatcher<SweptShape<Capsule>, SweptShape<Sphere> >::CheckIntersection(
    const Shape& arShape1,
    const Shape& arShape2) {
    const SweptShape<Capsule>& rSweptCapsule = static_cast<const SweptShape<Capsule>&>(arShape1);
    const SweptShape<Sphere>& rSweptSphere = static_cast<const SweptShape<Sphere>&>(arShape2);

    if (arShape1.HasFlag(1) && arShape2.HasFlag(1)) {
        NiPoint3 kRelVel = rSweptCapsule.Velocity - rSweptSphere.Velocity;
        return CheckCapCapRev(
            Capsule(rSweptSphere.InnerShape.Center, rSweptSphere.InnerShape.Center + (-kRelVel), rSweptSphere.InnerShape.fRadius),
            SweptShape<Capsule>(rSweptCapsule.InnerShape, kRelVel).InnerShape);
    }

    return CheckIntersectionDispatcher3<SweptShape<Capsule>, SweptShape<Sphere> >::CheckIntersection(
        rSweptCapsule,
        rSweptSphere);
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_5

// @f4 0x1409ae290
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_AABB_6

// @f4 0x1409ae2a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Box_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Box_6

// @f4 0x1409ae2b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_6

// @f4 0x1409ae2c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Cone_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Cone_6

// @f4 0x1409ae2d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_HalfSpace_6

// @f4 0x1409ae2e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule_Point_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Point_6

// @f4 0x1409ae2f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Capsule_Sphere_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Capsule_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Capsule_Sphere_6

// @f4 0x1409ae300
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_3(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Cone_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_3(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_4

// @f4 0x1409ae3f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_4

// @f4 0x1409ae4e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box_3(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box_3(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_4

// @f4 0x1409ae5e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_4

// @f4 0x1409ae6d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_4(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_5

// @f4 0x1409ae7c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_4

// @f4 0x1409ae8b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_4 {
struct Point3
{
    float x, y, z;

    Point3 RelativeTo(const Point3& origin) const
    {
        const Point3 result = { x - origin.x, y - origin.y, z - origin.z };
        return result;
    }
};

struct ShapeHeader
{
    uint16_t category;
    uint8_t mode;
    int8_t flags;

    bool HasLocalOrigin() const { return (flags & 2) ? true : false; }
};

struct Basis
{
    float xx, xy, xz;
    float yx, yy, yz;
    float zx, zy, zz;

    void CopyFrom(const Basis& other)
    {
        xx = other.xx;
        xy = other.xy;
        xz = other.xz;
        yx = other.yx;
        yy = other.yy;
        yz = other.yz;
        zx = other.zx;
        zy = other.zy;
        zz = other.zz;
    }
};

struct Query
{
    ShapeHeader header;
    uint32_t filter;
    Basis basis;
    Point3 position;
};

struct TargetGeometry
{
    uint32_t filter;
    Point3 lower;
    Point3 upper;
    float radius;
    Point3 position;
};

struct Target
{
    ShapeHeader header;
    TargetGeometry geometry;
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
bool CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_4(const Query* query, const Target* target);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_5(const Query* query, const TargetGeometry* target);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_4(const Query* query, const Target* target)
{
    if (query->header.HasLocalOrigin() && target->header.HasLocalOrigin())
    {
        const TargetGeometry& targetGeometry = target->geometry;
        const Point3 relativePosition = query->position.RelativeTo(targetGeometry.position);
        Query localQuery;
        localQuery.header.category = 0;
        localQuery.header.mode = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        localQuery.header.flags = 0;
        localQuery.filter = query->filter;
        localQuery.basis.CopyFrom(query->basis);
        localQuery.position = relativePosition;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_5(&localQuery, &targetGeometry);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_4(query, target);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_4

// @f4 0x1409ae9a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Sphere_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_4

// @f4 0x1409aea90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_5

// @f4 0x1409aeb80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_5

// @f4 0x1409aec70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_5

// @f4 0x1409aed60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_5

// @f4 0x1409aee50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_5

// @f4 0x1409aef40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Cone_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Cone;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Cone_Sphere_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_5

// @f4 0x1409af030
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_AABB_6

// @f4 0x1409af040
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box_5();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_Box_5();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Box_6

// @f4 0x1409af050
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_Capsule_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Capsule_6

// @f4 0x1409af060
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_5();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_5();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_6

// @f4 0x1409af070
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_HalfSpace_6

// @f4 0x1409af080
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Cone_Point_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Point_6

// @f4 0x1409af090
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Cone_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Cone_Sphere_6

// @f4 0x1409af0a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_4

// @f4 0x1409af180
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_4

// @f4 0x1409af260
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_4

// @f4 0x1409af340
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_4

// @f4 0x1409af420
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_4

// @f4 0x1409af500
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_4(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_5

// @f4 0x1409af5e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_4

// @f4 0x1409af6c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Sphere_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_4

// @f4 0x1409af7a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_5

// @f4 0x1409af880
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_5

// @f4 0x1409af960
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_5

// @f4 0x1409afa40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_5

// @f4 0x1409afb20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_5

// @f4 0x1409afc00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere_2(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_HalfSpace_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere_2(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_HalfSpace_Sphere_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_5

// @f4 0x1409afce0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_AABB_6

// @f4 0x1409afcf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Box_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Box_6

// @f4 0x1409afd00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Capsule_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Capsule_6

// @f4 0x1409afd10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Cone_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Cone_6

// @f4 0x1409afd20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_6

// @f4 0x1409afd30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_HalfSpace_Point_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Point_6

// @f4 0x1409afd40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_HalfSpace_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_HalfSpace_Sphere_6

// @f4 0x1409afd50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_4

// @f4 0x1409afe00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_4

// @f4 0x1409afeb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_4

// @f4 0x1409aff70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_4

// @f4 0x1409b0020
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_4

// @f4 0x1409b00d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_4(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_4(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_4

// @f4 0x1409b0180
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_4(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_5

// @f4 0x1409b0230
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Sphere_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_4

// @f4 0x1409b02e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_5

// @f4 0x1409b0390
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_5

// @f4 0x1409b0440
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_5

// @f4 0x1409b04f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_5

// @f4 0x1409b05a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

struct InnerB;

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    Vec3 v08;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_6(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_5(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        Vec3 v08 = a->inner.v08;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Point_address;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_6(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_5(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_5

// @f4 0x1409b0650
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_5 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point_address; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone_2; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0650
template <>
bool CheckIntersectionDispatcher<SweptShape<Point>, SweptShape<Sphere> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Point>& s1 = static_cast<const SweptShape<Point>&>(arShape1);
    const SweptShape<Sphere>& s2 = static_cast<const SweptShape<Sphere>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Point> rel(s1.mShape, s1.Translation - s2.Translation);
        return CheckIntersectionSweptSphere2(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Point>, SweptShape<Sphere> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_5

// @f4 0x1409b07c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_AABB_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_AABB_6

// @f4 0x1409b07d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_Box_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Box_6

// @f4 0x1409b07e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_Capsule_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Capsule_6

// @f4 0x1409b07f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_Cone_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Cone_6

// @f4 0x1409b0800
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_HalfSpace_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_HalfSpace_6

// @f4 0x1409b0810
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_SweptShape_Point_6();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_6(void)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Point_6();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_6

// @f4 0x1409b0820
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Point_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Point_Sphere_6

// @f4 0x1409b0830
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_4 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point_address; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone_2; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0830
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Sphere> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Sphere>& s2 = static_cast<const SweptShape<Sphere>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        return CheckIntersectionSweptSphere2(SweptShape<Sphere>(s1.mShape, s1.Translation - s2.Translation), s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Sphere> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_4

// @f4 0x1409b09b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_4

// @f4 0x1409b0a70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_4

// @f4 0x1409b0b30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Capsule(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Capsule(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_4

// @f4 0x1409b0bf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_4

// @f4 0x1409b0cb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_4

// @f4 0x1409b0d70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_4 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_5(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_5(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_4

// @f4 0x1409b0e30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_5 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

struct InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    Vec3 pos;
};

struct ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    InnerA inner;
};

struct ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    InnerB inner;
};

struct Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_4(Query* q, const InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_2(const ShapeA* a, const ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const ShapeA* a, const ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_Sphere;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_4(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_2(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_5

// @f4 0x1409b0ef0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_5 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point_address;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point_address; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone_2; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC1.Segment, arC2.Segment);
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return arC1.fRadius * arC1.fRadius >= CalculateDistanceSquared(arC1.Segment, arP2.Position);
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return arC2.fRadius * arC2.fRadius >= CalculateDistanceSquared(arC2.Segment, arP1.Position);
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC2.Segment, arS1.Center);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, AABB>(const SweptShape<Sphere>& arS1, const AABB& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, AABB>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Cone>(const SweptShape<Sphere>& arS1, const Cone& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Cone>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, HalfSpace>(const SweptShape<Sphere>& arS1, const HalfSpace& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, HalfSpace>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    return r * r >= distSq;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b0ef0
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<AABB> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<AABB>& s2 = static_cast<const SweptShape<AABB>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, AABB>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<AABB> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_5

// @f4 0x1409b1010
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_5 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A line segment: start, direction (end - start) and the direction's squared length.
struct SegmentShape
{
	NiPoint3 m_start;
	NiPoint3 m_direction;
	float m_lengthSquared;

	SegmentShape(const NiPoint3& a_start, const NiPoint3& a_end)
	{
		m_direction = a_end - a_start;
		m_lengthSquared = m_direction.SqrLength();
		m_start = a_start;
	}
};

extern bool CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

// A shape header: kind, a flag from a global setting.
struct ShapeHeader
{
	unsigned short m_kind;
	bool m_flag;
	bool m_unk03;

	ShapeHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), m_unk03(false) {}
};

// A capsule built on the stack: the header, the segment and the radius.
struct CapsuleShape : ShapeHeader
{
	SegmentShape m_segment;
	float m_radius;

	CapsuleShape(const NiPoint3& a_start, const NiPoint3& a_end, float a_radius) :
		m_segment(a_start, a_end), m_radius(a_radius)
	{
	}
};

// The part of the target handed on to the query (at +0x10 in the target).
struct QueryTarget70Part
{
	int m_unk00;  // 10 in the target
	int m_unk04;  // 14 in the target
	int m_unk08;  // 18 in the target
	int m_unk0C;  // 1C in the target
	int m_unk10;  // 20 in the target
	int m_unk14;  // 24 in the target
	int m_unk18;  // 28 in the target
	int m_unk1C;  // 2C in the target
	int m_unk20;  // 30 in the target
	int m_unk24;  // 34 in the target
	int m_unk28;  // 38 in the target
	int m_unk2C;  // 3C in the target
	int m_unk30;  // 40 in the target
	int m_unk34;  // 44 in the target
	int m_unk38;  // 48 in the target
	int m_unk3C;  // 4C in the target
	int m_unk40;  // 50 in the target
	int m_unk44;  // 54 in the target
	int m_unk48;  // 58 in the target
	int m_unk4C;  // 5C in the target
	int m_unk50;  // 60 in the target
	int m_unk54;  // 64 in the target
	int m_unk58;  // 68 in the target
	int m_unk5C;  // 6C in the target
};

// The target: flag bits at +3, the part at +0x10, its position at +0x70.
struct QueryTarget70
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	int m_unk08;             // 08
	int m_unk0C;             // 0C
	QueryTarget70Part m_part;  // 10
	NiPoint3 m_position;     // 70

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

// A bounding sphere: centre and radius.
struct NiBound
{
	NiPoint3 m_center;
	float m_radius;

	NiBound(const NiBound& a_other) : m_center(a_other.m_center), m_radius(a_other.m_radius) {}
};

// A capsule query shape: flag bits at +3 (bit 1: active), start at +8, radius at +0x14, end at +0x18.
struct CapsuleQuery
{
	unsigned char m_unk00;   // 00
	unsigned char m_unk01;   // 01
	unsigned char m_unk02;   // 02
	char m_bits;             // 03
	int m_unk04;             // 04
	NiBound m_bound;         // 08
	NiPoint3 m_end;          // 18

	bool IsActive() const { return (((unsigned int)m_bits >> 1) & 1) != 0; }
};

void CombatMathUtilities_CheckIntersection_Capsule_Box(CapsuleShape* a_capsule, QueryTarget70Part* a_target);
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_2(CapsuleQuery* a_shape, QueryTarget70* a_target);

// When both are active, queries a capsule from the shape's start to its end placed relative to the target (header
// kind 0, flag from the global setting); otherwise falls back to CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_2.
void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_5(CapsuleQuery* a_shape, QueryTarget70* a_target)
{
	if (a_shape->IsActive() && a_target->IsActive())
	{
		NiBound bound = a_shape->m_bound;
		CapsuleShape capsule(bound.m_center, bound.m_center + (a_shape->m_end - a_target->m_position), bound.m_radius);
		CombatMathUtilities_CheckIntersection_Capsule_Box(&capsule, &a_target->m_part);
	}
	else
	{
		CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_2(a_shape, a_target);
	}
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_5

// @f4 0x1409b1130
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_5 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone_2; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b1130
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Capsule> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Capsule>& s2 = static_cast<const SweptShape<Capsule>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Capsule>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Capsule> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_5

// @f4 0x1409b1260
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_5 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone_2; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC1.Segment, arC2.Segment);
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return arC1.fRadius * arC1.fRadius >= CalculateDistanceSquared(arC1.Segment, arP2.Position);
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return arC2.fRadius * arC2.fRadius >= CalculateDistanceSquared(arC2.Segment, arP1.Position);
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC2.Segment, arS1.Center);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, AABB>(const SweptShape<Sphere>& arS1, const AABB& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, AABB>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Cone>(const SweptShape<Sphere>& arS1, const Cone& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Cone>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, HalfSpace>(const SweptShape<Sphere>& arS1, const HalfSpace& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, HalfSpace>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    return r * r >= distSq;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b1260
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Cone> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Cone>& s2 = static_cast<const SweptShape<Cone>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Cone>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Cone> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_5

// @f4 0x1409b1380
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_5 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone_2; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC1.Segment, arC2.Segment);
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    return arC1.fRadius * arC1.fRadius >= CalculateDistanceSquared(arC1.Segment, arP2.Position);
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    return arC2.fRadius * arC2.fRadius >= CalculateDistanceSquared(arC2.Segment, arP1.Position);
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    return r * r >= CalculateDistanceSquared(arC2.Segment, arS1.Center);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, AABB>(const SweptShape<Sphere>& arS1, const AABB& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, AABB>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Cone>(const SweptShape<Sphere>& arS1, const Cone& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Cone>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, HalfSpace>(const SweptShape<Sphere>& arS1, const HalfSpace& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, HalfSpace>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Capsule>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    Capsule cap(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius);
    return CheckIntersection<Capsule, Point>(cap, arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Capsule>, Capsule>(const SweptShape<Capsule>& arS1, const Capsule& arS2) {
    Parallelogram para(arS1.mShape.Segment, arS1.Translation);
    float distSq = CalculateDistanceSquared(para, arS2.Segment);
    float r = arS1.mShape.fRadius + arS2.fRadius;
    return r * r >= distSq;
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b1380
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<HalfSpace> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<HalfSpace>& s2 = static_cast<const SweptShape<HalfSpace>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, HalfSpace>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<HalfSpace> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_5

// @f4 0x1409b14a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_5 {
extern "C" uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point;
extern "C" uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 row[3];
};

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
    NiPoint3 operator-(const NiPoint3& rhs) const { return NiPoint3(x - rhs.x, y - rhs.y, z - rhs.z); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

namespace CombatMathUtilities {

class LineSegment {
public:
    NiPoint3 Point;
    NiPoint3 Direction;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const LineSegment& r) : Point(r.Point), Direction(r.Direction), fLengthSquared(r.fLengthSquared) {}
    LineSegment(const NiPoint3& arP1, const NiPoint3& arP2)
        : Point(arP1), Direction(arP2 - arP1) {
        fLengthSquared = Direction.SqrLength();
    }
};

class Shape {
public:
    uint16_t usUnk00;
    uint8_t ucType;
    union {
        char cFlags;
        struct {
            bool bFlag0 : 1;
            bool bMoved : 1;
        };
    };

    Shape() {}
    explicit Shape(uint32_t a_type) : usUnk00(0), ucType(static_cast<uint8_t>(a_type)), cFlags(0) {}
    bool IsMoved() const { return ((static_cast<uint32_t>(cFlags) >> 1) & 1) != 0; }
};

template <class Derived>
class ShapeT : public Shape {
public:
    ShapeT() {}
    explicit ShapeT(uint32_t a_type) : Shape(a_type) {}
};

class Point : public ShapeT<Point> {
public:
    NiPoint3 Position;
};

class Sphere : public ShapeT<Sphere> {
public:
    NiPoint3 Center;
    float fRadius;
};

class AABB : public ShapeT<AABB> {
public:
    NiPoint3 Min;
    NiPoint3 Max;
};

class Capsule : public ShapeT<Capsule> {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arP1, const NiPoint3& arP2, float afRadius)
        : ShapeT<Capsule>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arP1, arP2), fRadius(afRadius) {}
};

class Cone : public ShapeT<Cone> {
public:
    NiPoint3 Apex;
    NiPoint3 Axis;
    float fAngleCos;
    float fAngleSin;
    float fLength;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    NiPoint3 Normal;
    float fConstant;
    NiPoint3 PointOnPlane;
};

class __declspec(align(16)) Box : public ShapeT<Box> {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

template <class T> class SweptShape;

namespace {
template <class T> struct SweptTypeID;
template <> struct SweptTypeID<Sphere> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Sphere; } };
template <> struct SweptTypeID<Cone> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone; } };
template <> struct SweptTypeID<Box> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box_2; } };
template <> struct SweptTypeID<Capsule> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Capsule; } };
template <> struct SweptTypeID<Point> { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Point; } };
template <> struct SweptTypeID<SweptShape<Cone> >;
template <> struct SweptTypeID<SweptShape<Box> >;
}  // namespace

template <class T>
class SweptShape : public ShapeT<SweptShape<T> > {
public:
    T mShape;
    NiPoint3 Translation;

    SweptShape(const T& arShape, const NiPoint3& arTrans)
        : ShapeT<SweptShape<T> >(SweptTypeID<T>::Get()), mShape(arShape), Translation(arTrans) {
        this->bMoved = false;
    }
};

namespace {
template <> struct SweptTypeID<SweptShape<Cone> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Cone_2; } };
template <> struct SweptTypeID<SweptShape<Box> > { static __forceinline uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_Box; } };
}  // namespace

class Parallelogram {
public:
    LineSegment Segment;
    NiPoint3 Translation;

    Parallelogram(const LineSegment& arSeg, const NiPoint3& arTrans)
        : Segment(arSeg), Translation(arTrans) {}
};

float CalculateDistanceSquared(const LineSegment& arSeg1, const LineSegment& arSeg2);
float CalculateDistanceSquared(const LineSegment& arSeg, const NiPoint3& arPt);
float CalculateDistanceSquared(const Parallelogram& arPara, const LineSegment& arSeg);

template <class S1, class S2>
bool CheckIntersection(const S1& arShape1, const S2& arShape2);

template <>
__forceinline bool CheckIntersection<Capsule, Capsule>(const Capsule& arC1, const Capsule& arC2) {
    float r = arC1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arC2.Segment);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Capsule, Point>(const Capsule& arC1, const Point& arP2) {
    float r = arC1.fRadius;
    float distSq = CalculateDistanceSquared(arC1.Segment, arP2.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Point, Capsule>(const Point& arP1, const Capsule& arC2) {
    float r = arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arP1.Position);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<Sphere, Capsule>(const Sphere& arS1, const Capsule& arC2) {
    float r = arS1.fRadius + arC2.fRadius;
    float distSq = CalculateDistanceSquared(arC2.Segment, arS1.Center);
    if (distSq <= r * r) {
        return true;
    }
    return false;
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Capsule>(const SweptShape<Sphere>& arS1, const Capsule& arS2) {
    return CheckIntersection<Capsule, Capsule>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <>
__forceinline bool CheckIntersection<SweptShape<Sphere>, Point>(const SweptShape<Sphere>& arS1, const Point& arS2) {
    return CheckIntersection<Capsule, Point>(Capsule(arS1.mShape.Center, arS1.mShape.Center + arS1.Translation, arS1.mShape.fRadius), arS2);
}

template <class T1>
__forceinline bool CheckIntersectionSweptSphere2(const SweptShape<T1>& arS1, const Sphere& arS2) {
    return CheckIntersection<T1, Capsule>(arS1.mShape, Capsule(arS2.Center, arS2.Center + (-arS1.Translation), arS2.fRadius));
}

template <class S1, class S2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const S1& arShape1, const S2& arShape2);
};

template <class S1, class S2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

// src: PC_PDB_2019 0x1409b14a0
template <>
bool CheckIntersectionDispatcher<SweptShape<Sphere>, SweptShape<Point> >::CheckIntersection(const Shape& arShape1, const Shape& arShape2) {
    const SweptShape<Sphere>& s1 = static_cast<const SweptShape<Sphere>&>(arShape1);
    const SweptShape<Point>& s2 = static_cast<const SweptShape<Point>&>(arShape2);
    if (arShape1.IsMoved() && arShape2.IsMoved()) {
        SweptShape<Sphere> rel(s1.mShape, s1.Translation - s2.Translation);
        return CombatMathUtilities::CheckIntersection<SweptShape<Sphere>, Point>(rel, s2.mShape);
    }
    return CheckIntersectionDispatcher3<SweptShape<Sphere>, SweptShape<Point> >::CheckIntersection(s1, s2);
}

}  // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_5

// @f4 0x1409b15d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_AABB_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_AABB_6

// @f4 0x1409b15e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Box_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Box_6

// @f4 0x1409b15f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Capsule_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Capsule_6

// @f4 0x1409b1600
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Cone_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Cone_6

// @f4 0x1409b1610
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_HalfSpace_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_HalfSpace_6

// @f4 0x1409b1620
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point_3();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_SweptShape_Sphere_Point_3();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_Point_6

// @f4 0x1409b1630
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_6 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Sphere_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_6(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_SweptShape_Sphere_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_SweptShape_Sphere_6

// @f4 0x1409b1640
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<AABB, AABB>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const AABB& box = static_cast<const AABB&>(shapeA);
    const AABB& otherBox = static_cast<const AABB&>(shapeB);
    if (otherBox.minimum.x > box.maximum.x || !(otherBox.maximum.x >= box.minimum.x) ||
        otherBox.minimum.y > box.maximum.y || !(otherBox.maximum.y >= box.minimum.y) ||
        otherBox.minimum.z > box.maximum.z || !(otherBox.maximum.z >= box.minimum.z))
        return false;
    return true;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB

// @f4 0x1409b1690
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape

// @f4 0x1409b16a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Box(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Box

// @f4 0x1409b16b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Capsule(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Capsule

// @f4 0x1409b16c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Cone(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Cone

// @f4 0x1409b16d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_HalfSpace

// @f4 0x1409b16e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Point(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Point

// @f4 0x1409b16f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Sphere(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Sphere

// @f4 0x1409b1700
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_2(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_2

// @f4 0x1409b1710
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_Box_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Box_2(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Box_2

// @f4 0x1409b1720
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_Capsule_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Capsule_2

// @f4 0x1409b1730
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_Cone_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Cone_2

// @f4 0x1409b1740
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_HalfSpace_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_HalfSpace_2

// @f4 0x1409b1750
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_SweptShape_Point_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Point_2(void)
{
    CombatMathUtilities_CheckIntersection_AABB_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Point_2

// @f4 0x1409b1760
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_AABB_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_AABB_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_SweptShape_Sphere_2

// @f4 0x1409b1770
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Box(void)
{
    CombatMathUtilities_CheckIntersection_AABB_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Box

// @f4 0x1409b1780
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Capsule(void)
{
    CombatMathUtilities_CheckIntersection_AABB_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Capsule

// @f4 0x1409b1790
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Cone(void)
{
    CombatMathUtilities_CheckIntersection_AABB_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Cone

// @f4 0x1409b17a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_AABB_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersection_AABB_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_HalfSpace

// @f4 0x1409b17f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Sphere(const void* shape, SphereShape* sphere)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_AABB_Sphere

// @f4 0x1409b1820
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box(void)
{
    CombatMathUtilities_CheckIntersection_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box

// @f4 0x1409b1830
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_AABB(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_AABB

// @f4 0x1409b1840
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape

// @f4 0x1409b1850
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Capsule(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Capsule

// @f4 0x1409b1860
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Cone(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Cone

// @f4 0x1409b1870
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_HalfSpace

// @f4 0x1409b1880
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Point(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Point

// @f4 0x1409b1890
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Sphere(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Sphere

// @f4 0x1409b18a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_AABB_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_AABB_2

// @f4 0x1409b18b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_2(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_2

// @f4 0x1409b18c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_Capsule_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Capsule_2

// @f4 0x1409b18d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_Cone_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Cone_2

// @f4 0x1409b18e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_HalfSpace_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_HalfSpace_2

// @f4 0x1409b18f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_SweptShape_Point_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Point_2(void)
{
    CombatMathUtilities_CheckIntersection_Box_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Point_2

// @f4 0x1409b1900
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Box_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Box_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_SweptShape_Sphere_2

// @f4 0x1409b1910
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_AABB(void)
{
    CombatMathUtilities_CheckIntersection_Box_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_AABB

// @f4 0x1409b1920
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Capsule(void)
{
    CombatMathUtilities_CheckIntersection_Box_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Capsule

// @f4 0x1409b1930
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Cone(void)
{
    CombatMathUtilities_CheckIntersection_Box_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Cone

// @f4 0x1409b1940
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersection_Box_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_HalfSpace

// @f4 0x1409b1950
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Box_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Point(void)
{
    CombatMathUtilities_CheckIntersection_Box_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Point

// @f4 0x1409b1960
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_Box(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Box(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Box_Sphere

// @f4 0x1409b1990
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment(capsuleFirst->segment, capsuleSecond->segment) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule

// @f4 0x1409b19d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_AABB(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_AABB

// @f4 0x1409b19e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Box(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Box

// @f4 0x1409b19f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape

// @f4 0x1409b1a00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Cone(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Cone

// @f4 0x1409b1a10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_HalfSpace

// @f4 0x1409b1a20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Point(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Point

// @f4 0x1409b1a30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Sphere(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Sphere

// @f4 0x1409b1a40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_AABB_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_AABB_2

// @f4 0x1409b1a50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Box_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Box_2(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Box_2

// @f4 0x1409b1a60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_2 {
// Same code as 0x141654f60 (matched). Original name unknown.

void CombatMathUtilities_CheckIntersection_SweptShape_Capsule(void*, void*);

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_2(void* apArg1, void* apArg2)
{
    CombatMathUtilities_CheckIntersection_SweptShape_Capsule(apArg2, apArg1);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_2

// @f4 0x1409b1a70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Cone_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Cone_2

// @f4 0x1409b1a80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_HalfSpace_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_HalfSpace_2

// @f4 0x1409b1a90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Point_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Point_2(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Point_2

// @f4 0x1409b1aa0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Capsule_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_SweptShape_Sphere_2

// @f4 0x1409b1ab0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_AABB(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_AABB

// @f4 0x1409b1ac0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Box(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Box

// @f4 0x1409b1ad0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Cone(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Cone

// @f4 0x1409b1ae0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Capsule_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersection_Capsule_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_HalfSpace

// @f4 0x1409b1af0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Point {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-overlap template). True when the point lies inside the capsule
// (squared distance to the segment at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Point(CapsuleShape* capsule, PointShape* other)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Point

// @f4 0x1409b1b20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Sphere {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the capsule and the sphere overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Capsule_Sphere

// @f4 0x1409b1b60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone(void)
{
    CombatMathUtilities_CheckIntersection_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone

// @f4 0x1409b1b70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_AABB(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_AABB

// @f4 0x1409b1b80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Box(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Box

// @f4 0x1409b1b90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Capsule(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Capsule

// @f4 0x1409b1ba0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape

// @f4 0x1409b1bb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_HalfSpace

// @f4 0x1409b1bc0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Point(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Point

// @f4 0x1409b1bd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Sphere(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Sphere

// @f4 0x1409b1be0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_AABB_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_AABB_2

// @f4 0x1409b1bf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_Box_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Box_2(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Box_2

// @f4 0x1409b1c00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_Capsule_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Capsule_2

// @f4 0x1409b1c10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_2(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_2

// @f4 0x1409b1c20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_HalfSpace_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_HalfSpace_2

// @f4 0x1409b1c30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_SweptShape_Point_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Point_2(void)
{
    CombatMathUtilities_CheckIntersection_Cone_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Point_2

// @f4 0x1409b1c40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Cone_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Cone_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_SweptShape_Sphere_2

// @f4 0x1409b1c50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_AABB(void)
{
    CombatMathUtilities_CheckIntersection_Cone_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_AABB

// @f4 0x1409b1c60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Box(void)
{
    CombatMathUtilities_CheckIntersection_Cone_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Box

// @f4 0x1409b1c70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Capsule(void)
{
    CombatMathUtilities_CheckIntersection_Cone_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Capsule

// @f4 0x1409b1c80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersection_Cone_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_HalfSpace

// @f4 0x1409b1c90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Cone_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Point(void)
{
    CombatMathUtilities_CheckIntersection_Cone_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Point

// @f4 0x1409b1ca0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_Cone(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_Cone(shape, sphere->center);
    return distanceSquared <= sphere->radius * sphere->radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Cone_Sphere

// @f4 0x1409b1cd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace

// @f4 0x1409b1ce0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_AABB(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_AABB

// @f4 0x1409b1cf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Box(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Box

// @f4 0x1409b1d00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Capsule(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Capsule

// @f4 0x1409b1d10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Cone(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Cone

// @f4 0x1409b1d20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape

// @f4 0x1409b1d30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Point(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Point

// @f4 0x1409b1d40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Sphere(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Sphere

// @f4 0x1409b1d50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_AABB_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_AABB_2

// @f4 0x1409b1d60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Box_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Box_2(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Box_2

// @f4 0x1409b1d70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Capsule_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Capsule_2

// @f4 0x1409b1d80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Cone_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Cone_2

// @f4 0x1409b1d90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_2(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_2

// @f4 0x1409b1da0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Point_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Point_2(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Point_2

// @f4 0x1409b1db0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_HalfSpace_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_HalfSpace_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_SweptShape_Sphere_2

// @f4 0x1409b1dc0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_AABB(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_AABB

// @f4 0x1409b1dd0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Box(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Box

// @f4 0x1409b1de0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Capsule(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Capsule

// @f4 0x1409b1df0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_HalfSpace_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Cone(void)
{
    CombatMathUtilities_CheckIntersection_HalfSpace_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_HalfSpace_Cone

// @f4 0x1409b1e70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point(void)
{
    CombatMathUtilities_CheckIntersection_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point

// @f4 0x1409b1e80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_AABB(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_AABB

// @f4 0x1409b1e90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Box(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Box

// @f4 0x1409b1ea0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Capsule(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Capsule

// @f4 0x1409b1eb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Cone(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Cone

// @f4 0x1409b1ec0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_HalfSpace

// @f4 0x1409b1ed0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape

// @f4 0x1409b1ee0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Sphere {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_Sphere();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Sphere(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_Sphere();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Sphere

// @f4 0x1409b1ef0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_AABB_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_AABB_2

// @f4 0x1409b1f00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_Box_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Box_2(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Box_2

// @f4 0x1409b1f10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_Capsule_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Capsule_2

// @f4 0x1409b1f20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_Cone_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Cone_2

// @f4 0x1409b1f30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_HalfSpace_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_HalfSpace_2

// @f4 0x1409b1f40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_Point_SweptShape_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_2(void)
{
    CombatMathUtilities_CheckIntersection_Point_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_2

// @f4 0x1409b1f50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Sphere_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Point_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Sphere_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_Point_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_SweptShape_Sphere_2

// @f4 0x1409b1fa0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Box {
// Same code as 0x141654f60 (matched). Original name unknown.

void CombatMathUtilities_CheckIntersection_Box_Point(void*, void*);

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Box(void* apArg1, void* apArg2)
{
    CombatMathUtilities_CheckIntersection_Box_Point(apArg2, apArg1);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Box

// @f4 0x1409b1fb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Capsule

// @f4 0x1409b1ff0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Cone {
// Same code as 0x141654f60 (matched). Original name unknown.

void CombatMathUtilities_CheckIntersection_Cone_Point(void*, void*);

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Cone(void* apArg1, void* apArg2)
{
    CombatMathUtilities_CheckIntersection_Cone_Point(apArg2, apArg1);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Cone

// @f4 0x1409b2030
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Sphere {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Point, Sphere>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Point& point = static_cast<const Point&>(shapeA);
    const Sphere& sphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Point_Sphere

// @f4 0x1409b2080
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Sphere, Sphere>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Sphere& otherSphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = sphere.center.x - otherSphere.center.x;
    const float offsetY = sphere.center.y - otherSphere.center.y;
    const float offsetZ = sphere.center.z - otherSphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius + otherSphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere

// @f4 0x1409b20d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_AABB {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_AABB();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_AABB(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_AABB();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_AABB

// @f4 0x1409b20e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Box {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Box();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Box(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Box();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Box

// @f4 0x1409b20f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Capsule {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Capsule();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Capsule(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Capsule();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Capsule

// @f4 0x1409b2100
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Cone {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Cone();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Cone(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Cone();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Cone

// @f4 0x1409b2110
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_HalfSpace {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_HalfSpace();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_HalfSpace(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_HalfSpace();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_HalfSpace

// @f4 0x1409b2120
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Point {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Point();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Point(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Point();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Point

// @f4 0x1409b2130
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape

// @f4 0x1409b2140
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_AABB_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_AABB_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_AABB_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_AABB_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_AABB_2

// @f4 0x1409b2150
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Box_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Box_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Box_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Box_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Box_2

// @f4 0x1409b2160
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Capsule_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Capsule_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Capsule_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Capsule_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Capsule_2

// @f4 0x1409b2170
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Cone_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Cone_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Cone_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Cone_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Cone_2

// @f4 0x1409b2180
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_HalfSpace_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_HalfSpace_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_HalfSpace_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_HalfSpace_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_HalfSpace_2

// @f4 0x1409b2190
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Point_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Point_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Point_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_Point_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_Point_2

// @f4 0x1409b21a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_2 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_2();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_2(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_Sphere_SweptShape_2();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_SweptShape_2

// @f4 0x1409b21b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_AABB {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_AABB(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_AABB

// @f4 0x1409b21f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Box {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_Box(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Box(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_Box(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Box

// @f4 0x1409b2220
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Capsule

// @f4 0x1409b2260
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Cone {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_Cone(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Cone(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_Cone(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Cone

// @f4 0x1409b22d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Point {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Sphere, Point>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Point& point = static_cast<const Point&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_Sphere_Point

// @f4 0x1409b23a0
namespace ns_CombatMathUtilities_CheckIntersection_Point_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool CombatMathUtilities_CheckIntersection_Point_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_Point_Capsule

// @f4 0x1409b2470
namespace ns_CombatMathUtilities_CheckIntersection_Sphere_AABB {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_Sphere_AABB(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_Sphere_AABB

// @f4 0x1409b24b0
namespace ns_CombatMathUtilities_CheckIntersection_Sphere_Box {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_Box(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersection_Sphere_Box(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_Box(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_Sphere_Box

// @f4 0x1409b24e0
namespace ns_CombatMathUtilities_CheckIntersection_Sphere_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool CombatMathUtilities_CheckIntersection_Sphere_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_Sphere_Capsule

// @f4 0x1409b2520
namespace ns_CombatMathUtilities_CheckIntersection_Sphere_Cone {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_Cone(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersection_Sphere_Cone(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_Cone(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_Sphere_Cone

// @f4 0x1409b25c0
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Clear {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Clear(SmallArray30* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Clear

// @f4 0x1409b2600
namespace ns_CombatMathUtilities_ShapeCollection_Clear {
// src: reasoned name. A small array of items kept inline when the top bit of its capacity word is set, with its count
// at +0x148.
struct ClearedInlineArray148 {
    uint32_t capacityAndFlag;  // 000
    uint32_t pad004;           // 004
    union {
        void* heapItems;         // 008
        char inlineItems[0x140]; // 008
    };
    uint32_t count;            // 148
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(ClearedInlineArray148* array);  // frees the items

// src: reasoned name (one instance of a clear template). Frees the items, when there are any, and empties the array.
void CombatMathUtilities_ShapeCollection_Clear(ClearedInlineArray148* array)
{
    void* items = (array->capacityAndFlag & 0x80000000) ? array->inlineItems : array->heapItems;
    if (items) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_Clear

// @f4 0x1409b2a20
namespace ns_ActorState_IsAttackingFromCover {
struct Object;

struct Object
{
	char pad00[0xc];
	unsigned int uc;
};

unsigned char ActorState_IsAttackingFromCover(Object* apThis)
{
	unsigned int v0 = apThis->uc;
	unsigned int v1 = ((v0 >> 0xb) & 7) - 2;
	if ((v1) <= 3)
	{
	if (!((((v0 >> 0xe) & 0xf) - 6) & 0xfffffffd))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_ActorState_IsAttackingFromCover

// @f4 0x1409b2a50
namespace ns_ActorState_IsInEdgeCover {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0xc];
    uint32_t bits;  // c
};

// src: reasoned name. Whether the 3-bit field at bits 11-13 is 4 or 5.
bool ActorState_IsInEdgeCover(const Record* record)
{
    return ((record->bits >> 11) & 7) - 4 <= 1;
}
}   // namespace ns_ActorState_IsInEdgeCover

// @f4 0x1409b2a70
namespace ns_BSTArray_MoveItems_GenericShape {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0xa0-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_MoveItems_GenericShape(SmallArray140* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0xa0);
}
}   // namespace ns_BSTArray_MoveItems_GenericShape

// @f4 0x1409b2ab0
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_MoveItems {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0xc-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_MoveItems(SmallArray30* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0xc);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_MoveItems

// @f4 0x1409b32d0
namespace ns_BSTArray_Remove_CombatMathUtilities {
// An element of 0xA0 bytes, opaque here.
struct SmallArrayItemA0
{
    char bytes[0xA0];
};

// A BSTSmallArray of 0xA0-byte items with a 0x140-byte inline buffer (the capacity's high bit marks inline storage).
// src: reasoned name (BSTSmallArrayHeapAllocator<0x140> is in the RTTI)
struct BSTSmallArray320ItemA0
{
    SmallArrayItemA0* GetData() { return (capacity & 0x80000000) ? inlineItems : heapData; }
    void RemoveItems(uint32_t index, uint32_t count);

    uint32_t capacity;                         // 000
    union {
        SmallArrayItemA0* heapData;            // 008
        SmallArrayItemA0 inlineItems[2];       // 008
    };
    BSTArrayBase base;                         // 148
};

// src: reasoned name (BSTArray::RemoveItems shape); removes count items starting at index
void BSTSmallArray320ItemA0::RemoveItems(uint32_t index, uint32_t count)
{
    if (count == base.size) {
        if (GetData())
            base.size = 0;
    } else {
        uint32_t tailCount = base.size - index - count;
        base.MoveItems(GetData(), index, index + count, tailCount, sizeof(SmallArrayItemA0));
        base.size -= count;
    }
}
}   // namespace ns_BSTArray_Remove_CombatMathUtilities

// @f4 0x1409b3350
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSizeC(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x38);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0xc);
    entries->size -= count;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove

// @f4 0x1409b38e0
namespace ns_CombatMathUtilities_Box_TransformPoint {
// Reference: saved FNV nicollisiontraversals.cpp InverseRotate; target additionally subtracts padded transform translation.
struct Vector {float x,y,z;Vector(){}Vector(float a,float b,float c):x(a),y(b),z(c){}Vector& operator=(const Vector& b){x=b.x;y=b.y;z=b.z;return *this;}};
struct Transform {void* field0;void* field8;float m00,m10,m20,field1c,m01,m11,m21,field2c,m02,m12,m22,field3c;Vector translation;Vector CombatMathUtilities_Box_TransformPoint(const Vector&)const;};
Vector Transform::CombatMathUtilities_Box_TransformPoint(const Vector& input)const{float x=input.x-translation.x;float y=input.y-translation.y;float z=input.z-translation.z;Vector result;result.x=y*m10+m00*x+m20*z;result.y=x*m01+y*m11+m21*z;result.z=m02*x+m12*y+z*m22;return result;}
}   // namespace ns_CombatMathUtilities_Box_TransformPoint

// @f4 0x1409b3980
namespace ns_CombatMathUtilities_Box_TransformVector {
struct Vec3
{
    float x;
    float y;
    float z;

    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Mat3
{
    float m[3][4];

    Vec3 operator*(const Vec3& v) const
    {
        return Vec3(*(m + 0)[0] * v.x + m[0][1] * v.y + m[0][0x2] * v.z,
                             *(1 + m)[0] * v.x + m[1][1u] * v.y + m[1][2u] * v.z,
                             m[2][0] * v.x + m[2][1] * v.y + m[0x2][2] * v.z);
    }
};

struct Box
{
    uint8_t pad0[0x10]; // +0x0
    Mat3 Rotation; // +0x10

    Vec3 CombatMathUtilities_Box_TransformVector(const Vec3& arVector) const;
};

Vec3 Box::CombatMathUtilities_Box_TransformVector(const Vec3& arVector) const
{
    return Rotation * arVector;
}
}   // namespace ns_CombatMathUtilities_Box_TransformVector

// @f4 0x142a72ab0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities

// @f4 0x142a72ae0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatMathUtilities {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatMathUtilities()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatMathUtilities

// @f4 0x142a72af0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMathUtilities {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMathUtilities;

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMathUtilities()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMathUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMathUtilities

// @f4 0x142a72b00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMathUtilities {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMathUtilities;

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMathUtilities()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMathUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMathUtilities

// @f4 0x142a72b10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMathUtilities {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMathUtilities;

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMathUtilities()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMathUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMathUtilities

// @f4 0x142a72b20
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_AABB {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_AABB_2;

void init_CombatMathUtilities_ShapeT_uiShapeType_AABB()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_AABB_2 = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_AABB

// @f4 0x142a72b40
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Box {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box;

void init_CombatMathUtilities_ShapeT_uiShapeType_Box()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_Box = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Box

// @f4 0x142a72b60
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Capsule {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule_2;

void init_CombatMathUtilities_ShapeT_uiShapeType_Capsule()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_Capsule_2 = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Capsule

// @f4 0x142a72b80
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Cone {
// init_CombatMathUtilities_ShapeT_uiShapeType_Cone: hand out the next sequential slot, remembering the previous one.
// The counter is copied to the "last issued" slot, then advanced and returned.
extern int32_t uiShapeTypeCounter;
extern int32_t CombatMathUtilities_ShapeT_uiShapeType_Cone_2;

int32_t init_CombatMathUtilities_ShapeT_uiShapeType_Cone()
{
    CombatMathUtilities_ShapeT_uiShapeType_Cone_2 = uiShapeTypeCounter;
    return ++uiShapeTypeCounter;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Cone

// @f4 0x142a72ba0
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_HalfSpace {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2;

void init_CombatMathUtilities_ShapeT_uiShapeType_HalfSpace()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2 = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_HalfSpace

// @f4 0x142a72bc0
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Point {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point_2;

void init_CombatMathUtilities_ShapeT_uiShapeType_Point()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_Point_2 = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Point

// @f4 0x142a72be0
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Sphere {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere_2;

void init_CombatMathUtilities_ShapeT_uiShapeType_Sphere()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_Sphere_2 = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Sphere

// @f4 0x142a72c00
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_AABB_2 {
// The next free id.
extern uint32_t uiShapeTypeCounter;
// The id taken here.
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_AABB;

// Start-up step: takes the next free id for this global.
void init_CombatMathUtilities_ShapeT_uiShapeType_AABB_2()
{
    CombatMathUtilities_ShapeT_uiShapeType_AABB = uiShapeTypeCounter++;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_AABB_2

// @f4 0x142a72c20
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Box_2 {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Box_2;

void init_CombatMathUtilities_ShapeT_uiShapeType_Box_2()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_Box_2 = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Box_2

// @f4 0x142a72c40
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Capsule_2 {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Capsule;

void init_CombatMathUtilities_ShapeT_uiShapeType_Capsule_2()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_Capsule = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Capsule_2

// @f4 0x142a72c60
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Cone_2 {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Cone;

void init_CombatMathUtilities_ShapeT_uiShapeType_Cone_2()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_Cone = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Cone_2

// @f4 0x142a72c80
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2 {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_HalfSpace;

void init_CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_HalfSpace = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_HalfSpace_2

// @f4 0x142a72ca0
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Point_2 {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Point;

void init_CombatMathUtilities_ShapeT_uiShapeType_Point_2()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_Point = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Point_2

// @f4 0x142a72cc0
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Sphere_2 {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_Sphere;

void init_CombatMathUtilities_ShapeT_uiShapeType_Sphere_2()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_uiShapeType_Sphere = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_Sphere_2

// @f4 0x142a72ce0
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType

// @f4 0x142a72d00
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType

// @f4 0x142a72d20
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType

// @f4 0x142a72d40
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType

// @f4 0x142a72d60
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType

// @f4 0x142a72d80
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType

// @f4 0x142a72da0
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType {
extern uint32_t uiShapeTypeCounter;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter;
    CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType = value;
    uiShapeTypeCounter = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType

// @f4 0x142a72dc0
namespace ns_init_DEG_15_CombatMathUtilities {
extern float DEG_1_CombatMathUtilities;
extern float real_41700000;
extern float DEG_15_CombatMathUtilities;

void init_DEG_15_CombatMathUtilities()
{
	DEG_15_CombatMathUtilities = real_41700000 * DEG_1_CombatMathUtilities;
}
}   // namespace ns_init_DEG_15_CombatMathUtilities

// @f4 0x142a72de0
namespace ns_init_DEG_1_CombatMathUtilities {
extern float DEG_TO_RAD_CombatMathUtilities;
extern float DEG_1_CombatMathUtilities;

void init_DEG_1_CombatMathUtilities()
{
    DEG_1_CombatMathUtilities = DEG_TO_RAD_CombatMathUtilities;
}
}   // namespace ns_init_DEG_1_CombatMathUtilities

// @f4 0x142a72e00
namespace ns_init_DEG_360_CombatMathUtilities {
extern float DEG_1_CombatMathUtilities;
extern float real_43b40000;
extern float DEG_360_CombatMathUtilities;

void init_DEG_360_CombatMathUtilities()
{
	DEG_360_CombatMathUtilities = real_43b40000 * DEG_1_CombatMathUtilities;
}
}   // namespace ns_init_DEG_360_CombatMathUtilities

// @f4 0x142a72e20
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatMathUtilities {
extern unsigned char EmptyIdentifierSC_CombatMathUtilities[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatMathUtilities()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatMathUtilities, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatMathUtilities

// @f4 0x142a72e30
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatMathUtilities {
extern float fHk2BSScaleSC_CombatMathUtilities;
extern float fBS2HkScaleSC_CombatMathUtilities;

float init_bhkConvert_fBS2HkScaleSC_CombatMathUtilities()
{
    fBS2HkScaleSC_CombatMathUtilities = 1.0f / fHk2BSScaleSC_CombatMathUtilities;
    return 1.0f / fHk2BSScaleSC_CombatMathUtilities;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatMathUtilities

// @f4 0x142a72e50
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMathUtilities {
extern float DEG_15_CombatMathUtilities;
extern float fMaxAngleToConsiderForwardC_CombatMathUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMathUtilities()
{
    fMaxAngleToConsiderForwardC_CombatMathUtilities = DEG_15_CombatMathUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMathUtilities

// @f4 0x142a72e70
namespace ns_init_Movement_Constants_fSmallAngleS_CombatMathUtilities {
extern float DEG_1_CombatMathUtilities;
extern float fSmallAngleS_CombatMathUtilities;

void init_Movement_Constants_fSmallAngleS_CombatMathUtilities()
{
    fSmallAngleS_CombatMathUtilities = DEG_1_CombatMathUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatMathUtilities

// @f4 0x142a72e90
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatMathUtilities {
extern float DEG_1_CombatMathUtilities;
extern float fSmallAngleSpeedS_CombatMathUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_CombatMathUtilities()
{
    fSmallAngleSpeedS_CombatMathUtilities = DEG_1_CombatMathUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatMathUtilities

// @f4 0x142a72eb0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatMathUtilities {
extern float fBS2HkScaleSC_CombatMathUtilities;
extern float vBS2HkScaleSC_CombatMathUtilities;
extern float vBS2HkScaleSC_m128_f32_1_CombatMathUtilities;
extern float vBS2HkScaleSC_m128_f32_2_CombatMathUtilities;

void init_bhkConvert_vBS2HkScaleSC_CombatMathUtilities()
{
	vBS2HkScaleSC_CombatMathUtilities = fBS2HkScaleSC_CombatMathUtilities;
	vBS2HkScaleSC_m128_f32_1_CombatMathUtilities = fBS2HkScaleSC_CombatMathUtilities;
	vBS2HkScaleSC_m128_f32_2_CombatMathUtilities = fBS2HkScaleSC_CombatMathUtilities;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatMathUtilities

// @f4 0x142a72ee0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatMathUtilities {
extern float fHk2BSScaleSC_CombatMathUtilities;
extern float vHk2BSScaleSC_CombatMathUtilities;
extern float vHk2BSScaleSC_m128_f32_1_CombatMathUtilities;
extern float vHk2BSScaleSC_m128_f32_2_CombatMathUtilities;

void init_bhkConvert_vHk2BSScaleSC_CombatMathUtilities()
{
	vHk2BSScaleSC_CombatMathUtilities = fHk2BSScaleSC_CombatMathUtilities;
	vHk2BSScaleSC_m128_f32_1_CombatMathUtilities = fHk2BSScaleSC_CombatMathUtilities;
	vHk2BSScaleSC_m128_f32_2_CombatMathUtilities = fHk2BSScaleSC_CombatMathUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatMathUtilities

// @f4 0x142bc5c10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities {
// Handle-referenced object: the low 10 bits of the count are the reference count; slot 1 deletes it.
class HandleObject
{
public:
    virtual ~HandleObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 0x08
};

// One slot of the global handle table: the object and its handle bookkeeping.
struct HandleEntry
{
    HandleObject* object;
    uint64_t bits;  // 0x08

    ~HandleEntry()
    {
        HandleObject* held = object;
        if (held && (_InterlockedDecrement(&held->handleRefCount) & 0x3ff) == 0)
            held->DeleteThis();
    }
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Exit-time destructor of the global handle table, last entry first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; remaining >= 0; --remaining)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities

// @f4 0x142bc5c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMathUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMathUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatMathUtilities

// @f4 0x142bc5c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMathUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMathUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatMathUtilities

// @f4 0x142bc5c90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMathUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMathUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatMathUtilities
