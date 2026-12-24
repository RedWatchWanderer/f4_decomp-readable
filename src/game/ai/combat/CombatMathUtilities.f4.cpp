// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x14094ce70
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_80 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    float v = y * rhs.y;
    v += x * rhs.x;
    v += z * rhs.z;
    return v;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class Cone;
extern NiPoint3 CalculateSupport(const Cone &, const NiPoint3 &);
class Cone : public Shape {
public:
  struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
  } Segment;
  float fRadius1, fRadius2;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return CalculateSupport(*this, dir);
  }
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &dir) {
  NiPoint3 radial = cone.Segment.Vector.cross(dir).cross(cone.Segment.Vector);
  radial.normalize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return dir.dot(top - base) < 0.f ? base : top;
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

extern NiPoint3 CalculateSupport(const SweptShape<SweptShape<Cone>> &,
                              const Point &, const NiPoint3 &);
template <>
// src: PC_PDB_2019 0x14094ce70
bool CheckIntersection<SweptShape<SweptShape<Cone>>, Point>(
    const SweptShape<SweptShape<Cone>> &arShape1, const Point &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_80

// @f4 0x140950090
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_99 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3 &pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }

  float dot(const NiPoint3 &rhs) const {
    float v = y * rhs.y;
    v += x * rhs.x;
    v += z * rhs.z;
    return v;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class HalfSpace;
extern NiPoint3 CalculateSupport(const HalfSpace &, const NiPoint3 &);
class HalfSpace : public Shape {
public:
  struct {
    NiPoint3 Normal;
    float fPosition;
  } m_Plane;
  NiPoint3 Point;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return CalculateSupport(*this, dir);
  }
};
extern const NiPoint3 NiPoint3_UNIT_Z;
extern const float real_46200000;

inline NiPoint3 CalculateSupport(const HalfSpace &space, const NiPoint3 &dir) {
  const NiPoint3 &n = space.m_Plane.Normal;
  if (dir.dot(n) < 0.f) {
    NiPoint3 delta = dir * (real_46200000 / sqrtf(dir.dot(dir)));
    return space.Point + delta;
  }
  NiPoint3 right = n.UnitCross(NiPoint3_UNIT_Z);
  NiPoint3 forward = n.cross(right);
  forward.normalize();
  float r = dir.dot(right), f = dir.dot(forward);
  right *= (r > 0.f ? 1.f : r < 0.f ? -1.f : 0.f) * real_46200000;
  forward *= (f > 0.f ? 1.f : f < 0.f ? -1.f : 0.f) * real_46200000;
  return space.Point + right + forward;
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

extern NiPoint3 CalculateSupport(const SweptShape<SweptShape<HalfSpace>> &,
                              const Point &, const NiPoint3 &);
template <>
// src: PC_PDB_2019 0x140950090
bool CheckIntersection<SweptShape<SweptShape<HalfSpace>>, Point>(
    const SweptShape<SweptShape<HalfSpace>> &arShape1, const Point &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_99

// @f4 0x1409532b0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_118 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result(*this);
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  NiPoint3 operator-() const {
    return NiPoint3(-x, -y, -z);
  }

};

namespace CombatMathUtilities {
class Point {
public:
    unsigned int shapeType;
    NiPoint3 Position;
    NiPoint3 Support(const NiPoint3&) const { return Position; }
};
template<class Shape> class SweptShape {
public:
    unsigned int shapeType;
    Shape mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = mShape.Support(dir);
        if (Translation.dot(dir) > 0.0f) v = v + Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409532b0
bool CheckIntersection<SweptShape<SweptShape<Point> >, Point>(const SweptShape<SweptShape<Point> > &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_118

// @f4 0x14095d230
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_175 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}
class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = CalculateSupport(mShape, dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14095d230
bool CheckIntersection<SweptShape<Box>, Point>(const SweptShape<Box> &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_175

// @f4 0x140963140
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_211 {
// src: PC_PDB_2019 0x140963140

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_207(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_204(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_207(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_207(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_211

// @f4 0x1409633d0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_212 {
// src: PC_PDB_2019 0x1409633d0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_208(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_205(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_208(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_208(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_212

// @f4 0x140963660
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_213 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = CalculateSupport(mShape, dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140963660
bool CheckIntersection<SweptShape<Cone>, Point>(const SweptShape<Cone> &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_213

// @f4 0x1409639e0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_214 {
// src: PC_PDB_2019 0x1409639e0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_211(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_207(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_211(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_211(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_214

// @f4 0x140963c70
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_215 {
// src: PC_PDB_2019 0x140963c70

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_212(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_208(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_212(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_212(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_215

// @f4 0x140963f00
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_216 {
// src: PC_PDB_2019 0x140963f00

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_213(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_209(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_213(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_213(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_216

// @f4 0x140966050
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_229 {
// src: PC_PDB_2019 0x140966050

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_226(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_222(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_226(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_226(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_229

// @f4 0x1409662e0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_230 {
// src: PC_PDB_2019 0x1409662e0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_227(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_223(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_227(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_227(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_230

// @f4 0x140966570
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_231 {
// src: PC_PDB_2019 0x140966570

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_228(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_224(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_228(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_228(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_231

// @f4 0x140966800
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_232 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}

class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = CalculateSupport(mShape, dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140966800
bool CheckIntersection<SweptShape<HalfSpace>, Point>(const SweptShape<HalfSpace> &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_232

// @f4 0x140966b80
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_233 {
// src: PC_PDB_2019 0x140966b80

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_230(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_226(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_230(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_230(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_233

// @f4 0x140966e10
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_234 {
// src: PC_PDB_2019 0x140966e10

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_231(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_227(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_231(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_231(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_234

// @f4 0x1409690b0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_247 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);

    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box &box, const NiPoint3 &direction) {
  NiPoint3 result = box.Center;
  for (int i = 0; i < 3; ++i) {
    const float *row = box.Orientation.m_pEntry[i];
    const NiPoint3 axis(row[0], row[1], row[2]);
    float projection = direction.dot(axis);
    float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
    result += axis * box.HalfExtents.component[i] * sign;
  }
  return result;
}
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  unsigned AddSlot() {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        sizeof(NiPoint3));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return index;
  }
  void Push(const NiPoint3 &p) {
    unsigned index = AddSlot();
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409690b0
bool CheckIntersection<SweptShape<Point>, Box>(
    const SweptShape<Point> &arShape1, const Box &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_247

// @f4 0x140969930
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_249 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 operator+(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x += right.x;
    result.y += right.y;
    result.z += right.z;
    return result;
  }
  NiPoint3 Cross(const NiPoint3 &pt) const {
    return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
  }
  void Unitize() {
    float fLength = sqrtf(x * x + y * y + z * z);
    if (fLength > 1e-06f) {
      float fRecip = 1.0f / fLength;
      x *= fRecip;
      y *= fRecip;
      z *= fRecip;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);

    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection) {
  const NiPoint3 &axis = arCone.Segment.Direction;
  NiPoint3 side = axis.Cross(arDirection).Cross(axis);
  side.Unitize();
  NiPoint3 bottom = arCone.Segment.Start + side * arCone.fRadius1;
  NiPoint3 top = arCone.Segment.Start + axis + side * arCone.fRadius2;
  return (top - bottom).dot(arDirection) >= 0.0f ? top : bottom;
}
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  unsigned AddSlot() {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        sizeof(NiPoint3));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return index;
  }
  void Push(const NiPoint3 &p) {
    unsigned index = AddSlot();
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140969930
bool CheckIntersection<SweptShape<Point>, Cone>(
    const SweptShape<Point> &arShape1, const Cone &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_249

// @f4 0x140969cf0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_250 {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  NiPoint3 operator+(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x += right.x;
    result.y += right.y;
    result.z += right.z;
    return result;
  }
  NiPoint3 Cross(const NiPoint3 &pt) const {
    return NiPoint3(y * pt.z - z * pt.y, z * pt.x - x * pt.z, x * pt.y - y * pt.x);
  }
  NiPoint3 UnitCross(const NiPoint3 &pt) const {
    NiPoint3 cross = Cross(pt);
    cross.Unitize();
    return cross;
  }
  void Unitize() {
    float fLength = sqrtf(x * x + y * y + z * z);
    if (fLength > 1e-06f) {
      float fRecip = 1.0f / fLength;
      x *= fRecip;
      y *= fRecip;
      z *= fRecip;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
    }
  }
};
extern NiPoint3 NiPoint3_ZERO_2;
extern NiPoint3 NiPoint3_UNIT_Z;
extern float real_46200000;
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);

    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}
class HalfSpace : public Shape {
public:
  // m_Plane (CombatMathUtilities::Plane: normal, constant) written out here: the bare name Plane is a shared Havok type.
  NiPoint3 m_PlaneNormal;
  float m_fPlaneConstant;
  NiPoint3 Point;
};
inline float Sign(float afValue) {
  return afValue > 0.0f ? 1.0f : afValue < 0.0f ? -1.0f : 0.0f;
}
inline NiPoint3 CalculateSupport(const HalfSpace &arHalfSpace, const NiPoint3 &arDirection) {
  NiPoint3 result = NiPoint3_ZERO_2;
  const NiPoint3 &normal = arHalfSpace.m_PlaneNormal;
  if (!(arDirection.dot(normal) >= 0.0f)) {
    result = arHalfSpace.Point + arDirection * (real_46200000 / sqrtf(arDirection.dot(arDirection)));
  } else {
    NiPoint3 tangent = normal.UnitCross(NiPoint3_UNIT_Z);
    NiPoint3 bitangent = normal.Cross(tangent);
    bitangent.Unitize();
    result = arHalfSpace.Point + tangent * (Sign(arDirection.dot(tangent)) * real_46200000) +
             bitangent * (Sign(arDirection.dot(bitangent)) * real_46200000);
  }
  return result;
}
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  unsigned AddSlot() {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        sizeof(NiPoint3));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return index;
  }
  void Push(const NiPoint3 &p) {
    unsigned index = AddSlot();
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140969cf0
bool CheckIntersection<SweptShape<Point>, HalfSpace>(
    const SweptShape<Point> &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_250

// @f4 0x14096a0b0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_251 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = mShape.Support(dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096a0b0
bool CheckIntersection<SweptShape<Point>, Point>(const SweptShape<Point> &arShape1, const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_251

// @f4 0x14096a480
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_252 {
// src: PC_PDB_2019 0x14096a480

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_248(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_245(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_248(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_248(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_252

// @f4 0x14096a710
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_253 {
// src: PC_PDB_2019 0x14096a710

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_249(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_246(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_249(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_249(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_253

// @f4 0x14096a9a0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_254 {
// src: PC_PDB_2019 0x14096a9a0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_250(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_247(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_250(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_250(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_254

// @f4 0x14096ac30
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_255 {
// src: PC_PDB_2019 0x14096ac30

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_251(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_248(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_251(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_251(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_255

// @f4 0x14096aec0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_256 {
// src: PC_PDB_2019 0x14096aec0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_252(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_249(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_252(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_252(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_256

// @f4 0x14096c0b0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_263 {
// src: PC_PDB_2019 0x14096c0b0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_259(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_256(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_259(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_259(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_263

// @f4 0x14096c340
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_264 {
// src: PC_PDB_2019 0x14096c340

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_260(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_257(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_260(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_260(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_264

// @f4 0x14096c5d0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_265 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = mShape.Support(dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
extern NiPoint3 CalculateSupport(const AABB &, const SweptShape<Point> &, const NiPoint3 &);
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096c5d0
bool CheckIntersection<AABB, SweptShape<Point> >(const AABB &arShape1, const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_265

// @f4 0x14096c9d0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Box {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> NiPoint3 CalculateSupport(const A &arShape1, const B &arShape2, const NiPoint3 &dir) {
  NiPoint3 a = arShape1.Support(dir);
  NiPoint3 b = CalculateSupport(arShape2, -dir);
  return a - b;
}
}

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Box(const CombatMathUtilities::AABB &arShape1, const CombatMathUtilities::Box &arShape2) {
  using CombatMathUtilities::CalculateSupport;
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Box

// @f4 0x14096d1b0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Cone {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> NiPoint3 CalculateSupport(const A &arShape1, const B &arShape2, const NiPoint3 &dir) {
  NiPoint3 a = arShape1.Support(dir);
  NiPoint3 b = CalculateSupport(arShape2, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096d1b0
bool CheckIntersection<AABB, Cone>(const AABB &arShape1, const Cone &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_Cone

// @f4 0x14096d520
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_HalfSpace {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}

class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> NiPoint3 CalculateSupport(const A &arShape1, const B &arShape2, const NiPoint3 &dir) {
  NiPoint3 a = arShape1.Support(dir);
  NiPoint3 b = CalculateSupport(arShape2, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096d520
bool CheckIntersection<AABB, HalfSpace>(const AABB &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_AABB_CombatMathUtilities_HalfSpace

// @f4 0x14096d890
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Box {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
}

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Box(const CombatMathUtilities::Box &arShape1, const CombatMathUtilities::Box &arShape2) {
  using CombatMathUtilities::CalculateSupport;
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Box

// @f4 0x14096dc00
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_266 {
// src: PC_PDB_2019 0x14096dc00

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_262(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_259(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_262(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_262(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_266

// @f4 0x14096de90
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_267 {
// src: PC_PDB_2019 0x14096de90

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_263(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_260(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_263(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_263(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_267

// @f4 0x14096f080
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_274 {
// src: PC_PDB_2019 0x14096f080

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_270(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_267(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_270(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_270(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_274

// @f4 0x14096f310
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_275 {
// src: PC_PDB_2019 0x14096f310

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_271(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_268(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_271(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_271(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_275

// @f4 0x14096f5a0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_276 {
// src: PC_PDB_2019 0x14096f5a0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_272(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_269(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_272(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_272(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_276

// @f4 0x14096f830
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_277 {
// src: PC_PDB_2019 0x14096f830

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_273(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_270(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_273(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_273(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_277

// @f4 0x14096fac0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_278 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct LineSegment {
  NiPoint3 Start, Vector;
  float fSquaredLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &direction) {
  NiPoint3 radial =
      cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
  radial.normalize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return direction.dot(top - base) < 0.0f ? base : top;
}
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * (&box.HalfExtents.x)[i] * sign;
    }
    return result;
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}

} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

// src: PC_PDB_2019 0x14096fac0
template <>
bool CheckIntersection<Box, SweptShape<Point>>(
    const Box &arShape1, const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_278

// @f4 0x14096fe80
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_AABB {
class NiPoint3 {
public:
  union {
    struct {
      float x, y, z;
    };
    float component[3];
  };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public Shape {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box &box, const NiPoint3 &direction) {
  NiPoint3 result = box.Center;
  for (int i = 0; i < 3; ++i) {
    const float *row = box.Orientation.m_pEntry[i];
    const NiPoint3 axis(row[0], row[1], row[2]);
    float projection = direction.dot(axis);
    float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
    result += axis * box.HalfExtents.component[i] * sign;
  }
  return result;
}

class AABB : public Shape {
public:
  NiPoint3 Min, Max;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return NiPoint3(dir.x > 0.0f ? Max.x : Min.x, dir.y > 0.0f ? Max.y : Min.y,
                    dir.z > 0.0f ? Max.z : Min.z);
  }
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14096fe80
bool CheckIntersection<Box, AABB>(const Box &arShape1, const AABB &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = CalculateSupport(arShape1, NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = CalculateSupport(arShape1, dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_AABB

// @f4 0x1409706c0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Cone {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
}

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Cone(const CombatMathUtilities::Box &arShape1, const CombatMathUtilities::Cone &arShape2) {
  using CombatMathUtilities::CalculateSupport;
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_Cone

// @f4 0x140970a30
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_HalfSpace {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140970a30
bool CheckIntersection<Box, HalfSpace>(const Box &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Box_CombatMathUtilities_HalfSpace

// @f4 0x140974d50
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Cone {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B> inline NiPoint3 CalculateSupport(const A &arShape1, const B &arShape2, const NiPoint3 &dir) {
  NiPoint3 a = CalculateSupport(arShape1, dir);
  NiPoint3 b = CalculateSupport(arShape2, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140974d50
bool CheckIntersection<Cone, Cone>(const Cone &arShape1, const Cone &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Cone

// @f4 0x140976020
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_300 {
// src: PC_PDB_2019 0x140976020

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_298(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_291(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_298(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_298(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_300

// @f4 0x1409762b0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_301 {
// src: PC_PDB_2019 0x1409762b0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_299(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_292(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_299(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_299(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_301

// @f4 0x140976540
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_302 {
// src: PC_PDB_2019 0x140976540

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_300(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_293(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_300(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_300(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_302

// @f4 0x1409767d0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_303 {
// src: PC_PDB_2019 0x1409767d0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_301(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_294(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_301(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_301(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_303

// @f4 0x140976a60
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_304 {
// src: PC_PDB_2019 0x140976a60

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_302(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_295(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_302(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_302(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_304

// @f4 0x140976cf0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_305 {
// src: PC_PDB_2019 0x140976cf0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_303(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_296(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_303(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_303(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_305

// @f4 0x140976f80
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_306 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct LineSegment {
  NiPoint3 Start, Vector;
  float fSquaredLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &direction) {
  NiPoint3 radial =
      cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
  radial.normalize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return direction.dot(top - base) < 0.0f ? base : top;
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}

} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

// src: PC_PDB_2019 0x140976f80
template <>
bool CheckIntersection<Cone, SweptShape<Point>>(
    const Cone &arShape1, const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_306

// @f4 0x140977340
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_AABB {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140977340
bool CheckIntersection<Cone, AABB>(const Cone &arShape1, const AABB &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = CalculateSupport(arShape1, NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = CalculateSupport(arShape1, dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_AABB

// @f4 0x1409776c0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Box {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x1409776c0
bool CheckIntersection<Cone, Box>(const Cone &arShape1, const Box &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Box

// @f4 0x140977ef0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_HalfSpace {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140977ef0
bool CheckIntersection<Cone, HalfSpace>(const Cone &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_HalfSpace

// @f4 0x140978640
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_HalfSpace {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}


}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140978640
bool CheckIntersection<HalfSpace, HalfSpace>(const HalfSpace &arShape1, const HalfSpace &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_HalfSpace

// @f4 0x1409789b0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_308 {
// src: PC_PDB_2019 0x1409789b0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_307(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_298(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_307(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_307(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_308

// @f4 0x140978c40
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_309 {
// src: PC_PDB_2019 0x140978c40

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_308(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_299(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_308(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_308(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_309

// @f4 0x140978ed0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_310 {
// src: PC_PDB_2019 0x140978ed0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_309(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_300(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_309(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_309(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_310

// @f4 0x14097a0c0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_317 {
// src: PC_PDB_2019 0x14097a0c0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_316(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_307(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_316(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_316(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_317

// @f4 0x14097a350
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_318 {
// src: PC_PDB_2019 0x14097a350

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_317(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_308(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_317(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_317(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_318

// @f4 0x14097a5e0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_319 {
// src: PC_PDB_2019 0x14097a5e0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_318(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_309(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_318(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_318(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_319

// @f4 0x14097a870
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_320 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                    x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
struct LineSegment {
  NiPoint3 Start, Vector;
  float fSquaredLength;
};
class Cone : public Shape {
public:
  LineSegment Segment;
  float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone &cone, const NiPoint3 &direction) {
  NiPoint3 radial =
      cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
  radial.normalize();
  const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
  const NiPoint3 top =
      radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
  return direction.dot(top - base) < 0.0f ? base : top;
}
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 UnitCross(const NiPoint3& a, const NiPoint3& b) {
    NiPoint3 result = a.cross(b);
    result.normalize();
    return result;
}
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = UnitCross(plane.m_Plane.Normal, NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 v = mShape.Support(dir);
    if (Translation.dot(dir) > 0.0f)
      v += Translation;
    return v;
  }
};
inline NiPoint3 CalculateSupport(const SweptShape<Point> &shape,
                                 const NiPoint3 &dir) {
  return shape.Support(dir);
}

} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B>
NiPoint3 CalculateSupport(const A &first, const B &second,
                          const NiPoint3 &dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
template <class A, class B> bool CheckIntersection(const A &, const B &);

// src: PC_PDB_2019 0x14097a870
template <>
bool CheckIntersection<HalfSpace, SweptShape<Point>>(
    const HalfSpace &arShape1, const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_320

// @f4 0x14097ac30
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_AABB {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}

class AABB : public Shape {
public:
    NiPoint3 Min, Max;
    NiPoint3 Support(const NiPoint3& dir) const {
        return NiPoint3(dir.x > 0.0f ? Max.x : Min.x,
                        dir.y > 0.0f ? Max.y : Min.y,
                        dir.z > 0.0f ? Max.z : Min.z);
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14097ac30
bool CheckIntersection<HalfSpace, AABB>(const HalfSpace &arShape1, const AABB &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = CalculateSupport(arShape1, NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = CalculateSupport(arShape1, dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_AABB

// @f4 0x14097afb0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Box {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
}

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Box(const CombatMathUtilities::HalfSpace &arShape1, const CombatMathUtilities::Box &arShape2) {
  using CombatMathUtilities::CalculateSupport;
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Box

// @f4 0x14097b7e0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Cone {
class NiPoint3 {
public:
  union { struct { float x, y, z; }; float component[3]; };
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class __declspec(align(16)) NiMatrix3 {
public:
    float m_pEntry[3][4];
};
struct LineSegment {
    NiPoint3 Start, Vector;
    float fSquaredLength;
};
class Cone : public Shape {
public:
    LineSegment Segment;
    float fRadius1, fRadius2;
};
inline NiPoint3 CalculateSupport(const Cone& cone, const NiPoint3& direction) {
    NiPoint3 radial = cone.Segment.Vector.cross(direction).cross(cone.Segment.Vector);
    radial.normalize();
    const NiPoint3 base = cone.Segment.Start + radial * cone.fRadius1;
    const NiPoint3 top = radial * cone.fRadius2 + (cone.Segment.Start + cone.Segment.Vector);
    return direction.dot(top - base) < 0.0f ? base : top;
}
class Box : public Shape {
public:
    NiMatrix3 Orientation;
    NiPoint3 Center, HalfExtents;
};
inline NiPoint3 CalculateSupport(const Box& box, const NiPoint3& direction) {
    NiPoint3 result = box.Center;
    for (int i = 0; i < 3; ++i) {
        const float* row = box.Orientation.m_pEntry[i];
        const NiPoint3 axis(row[0], row[1], row[2]);
        float projection = direction.dot(axis);
        float sign = projection > 0.0f ? 1.0f : projection < 0.0f ? -1.0f : 0.0f;
        result += axis * box.HalfExtents.component[i] * sign;
    }
    return result;
}

struct PlaneEquation {
    NiPoint3 Normal;
    float fPosition;
};
class HalfSpace : public Shape {
public:
    PlaneEquation m_Plane;
    NiPoint3 Point;
};
extern const float real_46200000;
extern const NiPoint3 NiPoint3_UNIT_Z;
inline NiPoint3 CalculateSupport(const HalfSpace &plane, const NiPoint3 &direction) {
    NiPoint3 d = direction;
    if (d.dot(plane.m_Plane.Normal) < 0.0f) {
        NiPoint3 center = plane.Point;
        center += d * (real_46200000 / sqrtf(d.dot(d)));
        return center;
    } else {
        NiPoint3 right = plane.m_Plane.Normal.UnitCross(NiPoint3_UNIT_Z);
        NiPoint3 forward = plane.m_Plane.Normal.cross(right);
        forward.normalize();
        const float rightProjection = d.dot(right);
        right *= real_46200000 * (rightProjection > 0.0f ? 1.0f : rightProjection < 0.0f ? -1.0f : 0.0f);
        const float forwardProjection = d.dot(forward);
        forward *= real_46200000 * (forwardProjection > 0.0f ? 1.0f : forwardProjection < 0.0f ? -1.0f : 0.0f);
        return plane.Point + right + forward;
    }
}
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template<class A, class B>
NiPoint3 CalculateSupport(const A& first, const B& second, const NiPoint3& dir) {
  const NiPoint3 a = CalculateSupport(first, dir);
  const NiPoint3 b = CalculateSupport(second, -dir);
  return a - b;
}
}

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Cone(const CombatMathUtilities::HalfSpace &arShape1, const CombatMathUtilities::Cone &arShape2) {
  using CombatMathUtilities::CalculateSupport;
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    simplex.Push(CalculateSupport(arShape1, arShape2, dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_HalfSpace_CombatMathUtilities_Cone

// @f4 0x14097bb50
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Point {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}

  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator-(const NiPoint3 &right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
};
namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType, Flags;
};
class Point : public Shape {
public:
  NiPoint3 m_Point;
  NiPoint3 Support(const NiPoint3 &) const { return m_Point; }
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity,
        12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14097bb50
bool CheckIntersection<Point, Point>(const Point &arShape1,
                                     const Point &arShape2) {
  Simplex simplex;
  NiPoint3 support1 = arShape1.Support(NiPoint3_UNIT_X);
  NiPoint3 support2 = arShape2.Support(-NiPoint3_UNIT_X);
  simplex.Push(support1 - support2);
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Point

// @f4 0x14097bde0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_321 {
// src: PC_PDB_2019 0x14097bde0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_323(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_311(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_323(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_323(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_321

// @f4 0x14097d260
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_329 {
// src: PC_PDB_2019 0x14097d260

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_331(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_319(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_331(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_331(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_329

// @f4 0x14097d4f0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_330 {
// src: PC_PDB_2019 0x14097d4f0

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_332(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_320(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_332(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_332(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_330

// @f4 0x14097d780
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_331 {
// src: PC_PDB_2019 0x14097d780

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_333(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_321(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_333(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_333(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_331

// @f4 0x14097da10
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_332 {
// src: PC_PDB_2019 0x14097da10

inline void* operator new(unsigned __int64, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}

class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& a) : x(a.x), y(a.y), z(a.z) {}
	NiPoint3& operator=(const NiPoint3& a) { z = a.z; y = a.y; x = a.x; return *this; }
	NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
	NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
	float Dot(const NiPoint3& a) const { return x * a.x + y * a.y + z * a.z; }
	float Length() const { return sqrtf(x * x + y * y + z * z); }
};

void BSTArrayBase_ctor(BSTArrayBase* apThis);
void BSTArrayBase_dtor(BSTArrayBase* apThis);

extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern float real_38d1b717;

template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
	BSTSmallArrayHeapAllocator() { uiCapacity = 0; bLocal = 1; }
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void* GetData() { return bLocal ? (void*)cBuffer : pHeap; }

	unsigned int uiCapacity : 31;
	unsigned int bLocal : 1;
	union
	{
		void* pHeap;
		char cBuffer[SIZE];
	};
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase
{
public:
	typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Allocator;

	BSTSmallArray() { BSTArrayBase_ctor(this); }
	~BSTSmallArray()
	{
		if (Allocator::GetData())
		{
			Allocator::BSTSmallArrayHeapAllocatorCore_Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
	}

	T* GetData() { return (T*)Allocator::GetData(); }
	T& back() { return GetData()[size - 1]; }

	void push_back(const T& a)
	{
		BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
		unsigned int uiIndex = AddUninitialized(kFunctor, Allocator::uiCapacity, sizeof(T));
		*(void**)&kFunctor = &BSTArrayBase_IAllocatorFunctor_vftable;
		T* p = GetData() + uiIndex;
		if (p)
			new (p) T(a);
	}
};

struct Shape1;
struct Shape2;

extern NiPoint3 NiPoint3_UNIT_X;

__declspec(noalias) NiPoint3 CombatMathUtilities_CalculateSupport_CombatMathUtilities_334(const Shape1& arShape1, const Shape2& arShape2, const NiPoint3& arDirection);
bool CombatMathUtilities_UpdateSimplex(BSTSmallArray<NiPoint3, 4>& arSimplex, NiPoint3& arDirection);

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_322(const Shape1& arShape1, const Shape2& arShape2)
{
	BSTSmallArray<NiPoint3, 4> simplex;
	simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_334(arShape1, arShape2, NiPoint3_UNIT_X));
	NiPoint3 dir = -simplex.back();
	char cResult = -1;
	for (unsigned int i = 0; cResult == -1 && i < 20; ++i)
	{
		simplex.push_back(CombatMathUtilities_CalculateSupport_CombatMathUtilities_334(arShape1, arShape2, dir));
		if (!(simplex.back().Dot(dir) >= 0.0f))
			cResult = 0;
		else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
			cResult = 1;
	}
	return cResult == 1;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_332

// @f4 0x14097dca0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_333 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
  NiPoint3 UnitCross(const NiPoint3& pt) const {
    NiPoint3 result = cross(pt);
    result.normalize();
    return result;
  }

  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float scale) {
    x *= scale;
    y *= scale;
    z *= scale;
    return *this;
  }
  float dot(const NiPoint3 &rhs) const {
    return x * rhs.x + y * rhs.y + z * rhs.z;
  }
  NiPoint3 operator*(float scale) const {
    NiPoint3 product(*this);
    product *= scale;
    return product;
  }
  NiPoint3 operator+(const NiPoint3 &rhs) const {
    return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z);
  }
  NiPoint3 cross(const NiPoint3 &rhs) const {
    return NiPoint3(y * rhs.z - z * rhs.y, z * rhs.x - x * rhs.z,
                 x * rhs.y - y * rhs.x);
  }
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3& right) const {
    NiPoint3 result(*this);
    result.x -= right.x;
    result.y -= right.y;
    result.z -= right.z;
    return result;
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  void normalize() {
    float length = sqrtf(dot(*this));
    if (length > 0.000001f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      *this = NiPoint3(0, 0, 0);
    }
  }
};
namespace CombatMathUtilities {
class Shape {
public:
    unsigned short usID;
    unsigned char ucType, Flags;
};
class Point : public Shape {
public:
    NiPoint3 m_Point;
    NiPoint3 Support(const NiPoint3&) const { return m_Point; }
};
template<class T> class SweptShape : public CombatMathUtilities::Shape {
public:
    T mShape;
    NiPoint3 Translation;
    NiPoint3 Support(const NiPoint3& dir) const {
        NiPoint3 v = mShape.Support(dir);
        if (Translation.dot(dir) > 0.0f)
            v += Translation;
        return v;
    }
};
}

class SmallAllocator48 {
public:
  unsigned int capacity : 31;
  unsigned int local : 1;
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return local ? buffer : heap; }
  SmallAllocator48() { capacity = 0; local = 1; }
};

extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

class Simplex : public SmallAllocator48, public BSTArrayBase {
public:
  Simplex() { BSTArrayBase_ctor(this); }
  ~Simplex() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
extern NiPoint3 CalculateSupport(const Point &, const SweptShape<Point> &, const NiPoint3 &);
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x14097dca0
bool CheckIntersection<Point, SweptShape<Point> >(const Point &arShape1, const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20) break;
    NiPoint3 sup1 = arShape1.Support(dir);
    simplex.Push(sup1 - arShape2.Support(-dir));
    if (!(simplex.Back().dot(dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_333

// @f4 0x1409b33d0
namespace ns_BSTArray_RemoveAt_BSTArrayIterator_CombatMathUtilities_GenericShape {
// src: PC_PDB_2019 0x1409b33d0

// Private stand-ins until include/ has the types.

namespace CombatMathUtilities
{
// src: PDB 1.10.155 (the size, 0xA0)
class GenericShape
{
public:
    uint8_t unknown000[0xA0];
};
}

// src: PDB 1.10.155 (members; QBuffer): the buffer is the allocator's own storage while uiUsingInternalBuffer is set,
// else the heap block it points to
class BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union and QBuffer); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (base, the constructors, the destructor and dereference with their parameters); the copy
// constructor member-wise and the destructor empty
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, end, GetIndex, Remove and RemoveAt with
// their parameters); the inline members with their bodies as the template defines them; an empty array gives a null
// iterator
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    unsigned int GetIndex(BSTArrayIterator<T> aWhere)
    {
        return static_cast<unsigned int>(&*aWhere - static_cast<T*>(this->QBuffer()));
    }

    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
};

// src: PDB 1.10.155
template <>
BSTArrayIterator<CombatMathUtilities::GenericShape> BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::RemoveAt(
    BSTArrayIterator<CombatMathUtilities::GenericShape> aWhere)
{
    const unsigned int uiIndex = GetIndex(aWhere);
    Remove(uiIndex, 1);
    if (QEmpty())
        return end();
    return BSTArrayIterator<CombatMathUtilities::GenericShape>(static_cast<CombatMathUtilities::GenericShape*>(QBuffer()) + uiIndex);
}
}   // namespace ns_BSTArray_RemoveAt_BSTArrayIterator_CombatMathUtilities_GenericShape
