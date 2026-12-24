// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x14097e660
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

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

    void GetPosition(NiPoint3& position) const { position = (minimum + maximum) * 0.5f; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void GetPosition(NiPoint3& position) const { shape.GetPosition(position); }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<SweptShape<SweptShape<AABB> >>(const Shape& shape, NiPoint3& position)
{
    static_cast<const SweptShape<SweptShape<AABB> >&>(shape).GetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14097e770
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_8 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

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

    void GetPosition(NiPoint3& position) const { position = (minimum + maximum) * 0.5f; }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void GetPosition(NiPoint3& position) const { shape.GetPosition(position); }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<SweptShape<AABB>>(const Shape& shape, NiPoint3& position)
{
    static_cast<const SweptShape<AABB>&>(shape).GetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_8
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14097e880
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_AABB {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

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

    void GetPosition(NiPoint3& position) const { position = (minimum + maximum) * 0.5f; }
};

template <class ShapeT>
void GetShapePosition(const Shape& shape, NiPoint3& position);

// src: reasoned name (the shape table's entry that returns the position of a shape)
template <>
void GetShapePosition<AABB>(const Shape& shape, NiPoint3& position)
{
    static_cast<const AABB&>(shape).GetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_GetShapeLocation_CombatMathUtilities_AABB
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140988430
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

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

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
    }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<SweptShape<AABB> >>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<SweptShape<AABB> >&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140988590
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_8 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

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

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
    }
};

// A shape that moves along a straight line.
template <class ShapeT>
class SweptShape : public Shape
{
public:
    ShapeT shape;
    NiPoint3 movement;

    void SetPosition(const NiPoint3& position) { shape.SetPosition(position); }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<SweptShape<AABB>>(Shape& shape, const NiPoint3& position)
{
    static_cast<SweptShape<AABB>&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_8
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409886f0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_AABB {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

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

    void SetPosition(const NiPoint3& position)
    {
        const NiPoint3 halfExtent = (maximum - minimum) * 0.5f;
        minimum = position - halfExtent;
        maximum = position + halfExtent;
    }
};

template <class ShapeT>
void SetShapePosition(Shape& shape, const NiPoint3& position);

// src: reasoned name (the shape table's entry that moves a shape to a new position)
template <>
void SetShapePosition<AABB>(Shape& shape, const NiPoint3& position)
{
    static_cast<AABB&>(shape).SetPosition(position);
}

}
}   // namespace ns_CombatMathUtilities_SetShapeLocation_CombatMathUtilities_AABB
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
