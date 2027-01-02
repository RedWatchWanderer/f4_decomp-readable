// Scaleform::Render::Rect<float>: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not written, because a type in it has no shared header yet: 3 x function: nested type of a template instance: Scaleform::Render::Rect<float>::BoundsType, 1 x function: nested type of a template instance: Scaleform::Render::Rect<float>::NoInitType.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Render_RectData_float.h"

namespace Scaleform { namespace Render { template<class T0> class Point; } }
namespace Scaleform { namespace Render { template<class T0> class Size; } }

namespace Scaleform {
namespace Render {
// An instance as the record shows it; the template itself has no header yet.
template<class T0> class Rect;
template<>
class Rect<float> : public Scaleform::Render::RectData<float>
{
public:
    Rect(float, float, float, float);
    Rect(float, float, const Scaleform::Render::Size<float> &);
    Rect(const Scaleform::Render::Point<float> &, const Scaleform::Render::Size<float> &);
    Rect(const Scaleform::Render::Point<float> &, const Scaleform::Render::Point<float> &);
    Rect(float, float);
    Rect(const Scaleform::Render::Size<float> &);
    Rect(const Scaleform::Render::Rect<float> &);
    Rect(float);
    Rect();
    void SetRect(const Scaleform::Render::Point<float> &, const Scaleform::Render::Size<float> &);
    void SetRect(float, float, const Scaleform::Render::Size<float> &);
    void SetRect(const Scaleform::Render::Point<float> &, const Scaleform::Render::Point<float> &);
    void SetRect(const Scaleform::Render::Rect<float> &);
    void SetRect(float, float);
    void SetRect(const Scaleform::Render::Size<float> &);
    void SetRect(float, float, float, float);
    Scaleform::Render::Rect<float> & SetLerp(const Scaleform::Render::Rect<float> &, const Scaleform::Render::Rect<float> &, float);
    void Clear();
    void Swap(Scaleform::Render::Rect<float> *);
    Scaleform::Render::Rect<float> & FromRectPS(const Scaleform::Render::Rect<float> *);
    void ToRectPS(Scaleform::Render::Rect<float> *) const;
    bool IsNull() const;
    bool IsEmpty() const;
    bool IsNormal() const;
    float X1() const;
    float Y1() const;
    float X2() const;
    float Y2() const;
    Scaleform::Render::Point<float> TopLeft() const;
    Scaleform::Render::Point<float> TopRight() const;
    Scaleform::Render::Point<float> BottomLeft() const;
    Scaleform::Render::Point<float> BottomRight() const;
    void SetTopLeft(const Scaleform::Render::Point<float> &);
    void SetTopRight(const Scaleform::Render::Point<float> &);
    void SetBottomLeft(const Scaleform::Render::Point<float> &);
    void SetBottomRight(const Scaleform::Render::Point<float> &);
    Scaleform::Render::Rect<float> TopSide(float) const;
    Scaleform::Render::Rect<float> BottomSide(float) const;
    Scaleform::Render::Rect<float> LeftSide(float) const;
    Scaleform::Render::Rect<float> RightSide(float) const;
    Scaleform::Render::Point<float> Center() const;
    float HCenter() const;
    float VCenter() const;
    void SetCenter(float, float);
    void SetCenter(const Scaleform::Render::Point<float> &);
    void SetHCenter(float);
    void SetVCenter(float);
    float Width() const;
    float Height() const;
    float CheckedWidth() const;
    float CheckedHeight() const;
    Scaleform::Render::Size<float> GetSize() const;
    Scaleform::Render::Size<float> CheckedSize() const;
    void SetSize(const Scaleform::Render::Size<float> &);
    void SetSize(float, float);
    void SetWidth(float);
    void SetHeight(float);
    float Area() const;
    void SetHRange(float, float);
    void SetVRange(float, float);
    Scaleform::Render::Rect<float> & Offset(const Scaleform::Render::Point<float> &);
    Scaleform::Render::Rect<float> & Offset(float, float);
    Scaleform::Render::Rect<float> & OffsetX(float);
    Scaleform::Render::Rect<float> & OffsetY(float);
    Scaleform::Render::Rect<float> & Expand(float, float);
    Scaleform::Render::Rect<float> & Expand(float);
    Scaleform::Render::Rect<float> & Expand(float, float, float, float);
    Scaleform::Render::Rect<float> & HExpand(float, float);
    Scaleform::Render::Rect<float> & HExpand(float);
    Scaleform::Render::Rect<float> & VExpand(float, float);
    Scaleform::Render::Rect<float> & VExpand(float);
    Scaleform::Render::Rect<float> & ExpandToPoint(float, float);
    Scaleform::Render::Rect<float> & ExpandToPoint(const Scaleform::Render::Point<float> &);
    Scaleform::Render::Rect<float> & Contract(float, float);
    Scaleform::Render::Rect<float> & Contract(float);
    Scaleform::Render::Rect<float> & Contract(float, float, float, float);
    Scaleform::Render::Rect<float> & HContract(float, float);
    Scaleform::Render::Rect<float> & HContract(float);
    Scaleform::Render::Rect<float> & VContract(float, float);
    Scaleform::Render::Rect<float> & VContract(float);
    Scaleform::Render::Rect<float> & Clamp(float, float, float, float);
    Scaleform::Render::Rect<float> & Clamp(const Scaleform::Render::Rect<float> &);
    Scaleform::Render::Rect<float> & HClamp(const Scaleform::Render::Rect<float> &);
    Scaleform::Render::Rect<float> & HClamp(float, float);
    Scaleform::Render::Rect<float> & VClamp(const Scaleform::Render::Rect<float> &);
    Scaleform::Render::Rect<float> & VClamp(float, float);
    Scaleform::Render::Rect<float> & Union(const Scaleform::Render::Rect<float> &);
    Scaleform::Render::Rect<float> & Union(float, float, float, float);
    Scaleform::Render::Rect<float> & Intersect(const Scaleform::Render::Rect<float> &);
    Scaleform::Render::Rect<float> & Intersect(float, float, float, float);
    void Normalize();
    void NormalizeX();
    void NormalizeY();
    Scaleform::Render::Rect<float> Normal() const;
    bool Contains(const Scaleform::Render::Rect<float> &) const;
    bool Contains(const Scaleform::Render::Point<float> &) const;
    bool Contains(float, float) const;
    bool Intersects(const Scaleform::Render::Rect<float> &) const;
    bool IntersectsEdge(const Scaleform::Render::Rect<float> &, float, float, float, float) const;
    bool IntersectsEdge(const Scaleform::Render::Rect<float> &, float) const;
    Scaleform::Render::Point<float> ClampPoint(const Scaleform::Render::Point<float> &) const;
    bool IntersectRect(Scaleform::Render::Rect<float> *, const Scaleform::Render::Rect<float> &) const;
    void UnionRect(Scaleform::Render::Rect<float> *, const Scaleform::Render::Rect<float> &) const;
    const Scaleform::Render::Rect<float> & operator=(const Scaleform::Render::Rect<float> &);
    const Scaleform::Render::Rect<float> & operator+=(float);
    const Scaleform::Render::Rect<float> & operator+=(const Scaleform::Render::Point<float> &);
    Scaleform::Render::Rect<float> & operator-=(float);
    Scaleform::Render::Rect<float> & operator-=(const Scaleform::Render::Point<float> &);
    const Scaleform::Render::Rect<float> & operator|=(const Scaleform::Render::Rect<float> &);
    const Scaleform::Render::Rect<float> & operator&=(const Scaleform::Render::Rect<float> &);
    bool operator==(const Scaleform::Render::Rect<float> &) const;
    bool operator!=(const Scaleform::Render::Rect<float> &) const;
    const Scaleform::Render::Rect<float> operator-(float) const;
    const Scaleform::Render::Rect<float> operator-(const Scaleform::Render::Point<float> &) const;
    const Scaleform::Render::Rect<float> operator-() const;
    const Scaleform::Render::Rect<float> operator+(const Scaleform::Render::Rect<float> &) const;
    const Scaleform::Render::Rect<float> operator+(float) const;
    const Scaleform::Render::Rect<float> operator+(const Scaleform::Render::Point<float> &) const;
    const Scaleform::Render::Rect<float> operator|(const Scaleform::Render::Rect<float> &) const;
    const Scaleform::Render::Rect<float> operator&(const Scaleform::Render::Rect<float> &) const;
};   // size 0x10
}
}

typedef Scaleform::Render::Rect<float> inst_Scaleform_Render_Rect_float;
static_assert(sizeof(inst_Scaleform_Render_Rect_float) == 0x10, "sizeof(inst_Scaleform_Render_Rect_float)");
