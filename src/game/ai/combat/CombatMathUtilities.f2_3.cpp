// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include <float.h>
#include <new>

// @f4 0x1408cb860
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3 {
// CombatMathUtilities::CalculateSupport(Capsule): GJK support point of a capsule (segment end facing the direction,
// pushed out by the radius along the unit direction). Builds on earlier contributors' attempts (Normalized helper,
// endpoint ternary). Q14: the length sum is written y*y + x*x + z*z (gives the game's x*x-first register order under
// /fp:fast), and the start point is copied through a helper returning a new NiPoint3 (stops the Start.x load being
// hoisted above the branch).
#define NIPOINT3_SPECIAL_MEMBERS

extern const float real_3f800000;
extern const float real_358637bd;

inline float Dot(const NiPoint3 &a, const NiPoint3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline void Unitize(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir = arDirection;
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateSupport_CombatMathUtilities_Capsule_NiPoint3
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408da9a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_58 {
// CombatMathUtilities::CalculateDistance<SweptShape<SweptShape<Capsule>>,Point> 0x1408da9a0: GJK distance between a
// twice swept capsule and a point. Built under /fp:fast. Port of an earlier contributor's near miss for
// <SweptShape<Capsule>,Point> (0x1408f8170: Capsule twin, CopyPoint false branch) and of the matched
// <SweptShape<SweptShape<Cone>>,Point> 0x1408ded00 (first push copies straight from the out-of-line pair support).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}
template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection) {
  NiPoint3 p = CalculateSupport(arShape1, arDirection);
  NiPoint3 q = CalculateSupport(arShape2, -arDirection);
  return p - q;
}

// Q14: loop-site twin of the double swept support: Capsule support inlined, each sweep's translation reached through a
// local reference (Q14 alias); plain member expressions (or float locals) make the compiler multiply the direction in
// place instead of copies of the translation.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<SweptShape<Capsule> > &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupportInlined(arShape.mShape.mShape, arDirection);
  const NiPoint3 &kT1 = arShape.mShape.Translation;
  if (Dot(arDirection, kT1) > 0.0f)
    kSupport += kT1;
  const NiPoint3 &kT = arShape.Translation;
  if (Dot(arDirection, kT) > 0.0f)
    kSupport += kT;
  return kSupport;
}
template <class Second>
__forceinline NiPoint3 SupportInlined(const SweptShape<SweptShape<Capsule> > &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408da9a0
float CalculateDistance(const SweptShape<SweptShape<Capsule> > &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float minimum = 0.0f;
  float distance = FLT_MAX;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_58
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408ded00
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_77 {
// CombatMathUtilities::CalculateDistance<SweptShape<SweptShape<Cone>>,Point>: GJK distance between a twice swept cone and a point.
// Builds on earlier contributors' GJK recipes for this file (Box/AABB, Cone/AABB, Cone/Capsule, SweptShape<AABB>/Box):
// noalias UpdateClosestPoint declaration, support results named before subtracting. Length here is sqrtf(Dot(a, a)).
// The Minkowski support CalculateSupport<First,Second>(a, b, d) is the real template (its SweptShape<Box>,Point instance
// matches its own address 0x140930520 on a local pack); here the first push copies straight from its returned value.
// Builds on the matched SweptShape<Cone>,Point twin 0x1408fc490 of the same file.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public ShapeT<Cone> {
public:
  LineSegment Segment;
  float fRadius1;
  float fRadius2;
};

class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cb980
NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
// src: PC_PDB_2019 0x140926010
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}

// Q14: loop-site twin of the double swept support. The game inlines it in the GJK loop with the direction kept in
// registers: the Cone call gets its own temporary copy, the inner sweep's Dot reads the direction (its y term from the
// translation member directly), the outer sweep multiplies it in place by its translation (statement order, Q14).
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<SweptShape<Cone> > &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kDir = -arDirection;
  NiPoint3 kSupport = CalculateSupport(arShape.mShape.mShape, NiPoint3(kDir));
  NiPoint3 kT1;
  kT1.y = arShape.mShape.Translation.y;
  kT1.x = arShape.mShape.Translation.x;
  kT1.z = arShape.mShape.Translation.z;
  float fY = arShape.mShape.Translation.y * kDir.y;
  if (fY + kDir.x * kT1.x + kDir.z * kT1.z > 0.0f)
    kSupport += kT1;
  NiPoint3 kT;
  kT.y = arShape.Translation.y;
  kT.x = arShape.Translation.x;
  kT.z = arShape.Translation.z;
  kDir.x *= kT.x;
  kDir.y *= kT.y;
  kDir.z *= kT.z;
  float fZ = kDir.z;
  float fDot = kDir.x + kDir.y;
  if (fDot + fZ > 0.0f)
    kSupport += kT;
  return kSupport;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<SweptShape<Cone> > &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408ded00
float CalculateDistance(const SweptShape<SweptShape<Cone> > &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_77
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408e2fa0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_96 {
// CombatMathUtilities::CalculateDistance<SweptShape<SweptShape<HalfSpace>>,Point>: GJK distance between a twice swept half space and a point.
// Builds on earlier contributors' GJK recipes for this file (Box/AABB, Cone/AABB, Cone/Capsule, SweptShape<AABB>/Box):
// noalias UpdateClosestPoint declaration, support results named before subtracting. Length here is sqrtf(Dot(a, a)).
// The Minkowski support CalculateSupport<First,Second>(a, b, d) is the real template (its SweptShape<Box>,Point instance
// matches its own address 0x140930520 on a local pack); here the first push copies straight from its returned value.
// Builds on the matched SweptShape<Cone>,Point twin 0x1408fc490 and SweptShape<SweptShape<Cone>>,Point 0x1408ded00.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class Plane {
public:
  NiPoint3 Normal;
  float fConstant;
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  Plane m_Plane;
  NiPoint3 Point;
};

class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cbe90
NiPoint3 CalculateSupport(const HalfSpace &arHalfSpace, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
// src: PC_PDB_2019 0x140928470
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}

// Q14: loop-site twin of the double swept support. The game inlines it in the GJK loop with the direction kept in
// registers: the HalfSpace call gets its own temporary copy, the inner sweep's Dot reads the direction (its y term from the
// translation member directly), the outer sweep multiplies it in place by its translation (statement order, Q14).
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<SweptShape<HalfSpace> > &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kDir = -arDirection;
  NiPoint3 kSupport = CalculateSupport(arShape.mShape.mShape, NiPoint3(kDir));
  NiPoint3 kT1;
  kT1.y = arShape.mShape.Translation.y;
  kT1.x = arShape.mShape.Translation.x;
  kT1.z = arShape.mShape.Translation.z;
  float fY = arShape.mShape.Translation.y * kDir.y;
  if (fY + kDir.x * kT1.x + kDir.z * kT1.z > 0.0f)
    kSupport += kT1;
  NiPoint3 kT;
  kT.y = arShape.Translation.y;
  kT.x = arShape.Translation.x;
  kT.z = arShape.Translation.z;
  kDir.x *= kT.x;
  kDir.y *= kT.y;
  kDir.z *= kT.z;
  float fZ = kDir.z;
  float fDot = kDir.x + kDir.y;
  if (fDot + fZ > 0.0f)
    kSupport += kT;
  return kSupport;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<SweptShape<HalfSpace> > &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408e2fa0
float CalculateDistance(const SweptShape<SweptShape<HalfSpace> > &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_96
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408e7240
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_115 {
// CombatMathUtilities::CalculateDistance<SweptShape<SweptShape<Point>>,Point> 0x1408e7240: GJK distance between a twice
// swept point and a point. Built under /fp:fast; the tolerance is a named constant so it stays a memory operand.
// Builds on earlier contributors' attempts of 2026-12-04 (best_1/best_2: both supports inlined, the swept support
// __forceinline) and the matched sibling recipes of this file.
// Q14 debt: the loop site uses a twin of the double swept support whose outer sweep is written in the mixed form the
// game shows (x and y of the sweep as float locals multiplied with the direction in place, z through a reference alias
// of the sweep, which the game copies); the reference aliases rDirection and rSimplex were found with the offline
// permuter (each moves a register/schedule choice to the game's).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

static const float kTolerance = 0.0001f;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  NiPoint3 Normal;
  float Distance;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};
extern const float real_3f800000;
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.Position; }
template <class T>
__forceinline NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  const NiPoint3 &rDirection = arDirection;
  NiPoint3 r = CalculateSupport(arShape.Shape, rDirection);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}

template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
// Q14: loop-site twin of the double swept support (outer sweep written out).
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<SweptShape<Point> > &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r = CalculateSupport(arShape.Shape, arDirection);
  const NiPoint3 &kT = arShape.Sweep;
  const float fTy = arShape.Sweep.y;
  const float fTx = arShape.Sweep.x;
  if (arDirection.x * fTx + arDirection.y * fTy + arDirection.z * kT.z > 0.0f)
    { r.x += fTx; r.y += fTy; r.z += kT.z; }
  return r;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<SweptShape<Point> > &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408e7240
float CalculateDistance(const SweptShape<SweptShape<Point> > &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, -point));
    distance = Length(point);
    BSTSmallArray<NiPoint3, 4> &rSimplex = simplex;
    const float projection = Dot(point, rSimplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * kTolerance) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_115
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408ee1e0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_147 {
// CombatMathUtilities::CalculateDistance<SweptShape<AABB>,SweptShape<Point> >: GJK distance.
// Port of the matched SweptShape<AABB>,AABB (0x1408ee6b0); the first push calls the support difference
// CalculateSupport<SweptShape<AABB>,SweptShape<Point> > (0x14092e180) out of line; the loop inlines both supports.
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting) and the SweptShape<AABB>/Box near miss.
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop via a __forceinline helper (Q14).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// src: PC_PDB_2019 0x14092e180
template <class First, class Second>
NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection);
// Q14: loop-site twins of CalculateSupport(SweptShape) (same results, the game's inlined schedule): AABB part
// member-assigned z,y,x; Translation read once into floats in y,x,z order.
__forceinline NiPoint3 SweptLoopA(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.z = arDirection.z > 0.0f ? arShape.mShape.Max.z : arShape.mShape.Min.z;
  kSupport.y = arDirection.y > 0.0f ? arShape.mShape.Max.y : arShape.mShape.Min.y;
  kSupport.x = arDirection.x > 0.0f ? arShape.mShape.Max.x : arShape.mShape.Min.x;
  const float fTy = arShape.Translation.y, fTx = arShape.Translation.x, fTz = arShape.Translation.z;
  if (arDirection.x * fTx + arDirection.y * fTy + arDirection.z * fTz > 0.0f) {
    kSupport.x += fTx;
    kSupport.y += fTy;
    kSupport.z += fTz;
  }
  return kSupport;
}
template <class T> __forceinline NiPoint3 SweptLoopB(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  const float fTy = arShape.Translation.y, fTx = arShape.Translation.x, fTz = arShape.Translation.z;
  if (arDirection.x * fTx + arDirection.y * fTy + arDirection.z * fTz > 0.0f) {
    kSupport.x += fTx;
    kSupport.y += fTy;
    kSupport.z += fTz;
  }
  return kSupport;
}
// Q14: the game calls the swept support out of line at the first push and inlines it in the loop;
// __forceinline on this loop-site helper reproduces that.
template <class First, class Second>
__forceinline NiPoint3 SupportLoop(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = SweptLoopA(a, d);
  NiPoint3 q = SweptLoopB(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408ee1e0
float CalculateDistance(const SweptShape<AABB> &arShape1, const SweptShape<Point> &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_147
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408ee6b0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_148 {
// CombatMathUtilities::CalculateDistance<SweptShape<AABB>,AABB>: GJK distance.
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting) and the SweptShape<AABB>/Box near miss.
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop via a __forceinline helper (Q14).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
// Q14: the game calls the swept support out of line at the first push and inlines it in the loop;
// __forceinline on this loop-site helper reproduces that.
template <class First, class Second>
__forceinline NiPoint3 SupportLoop(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408ee6b0
float CalculateDistance(const SweptShape<AABB> &arShape1, const AABB &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_148
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408eebc0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_149 {
// CombatMathUtilities::CalculateDistance<SweptShape<AABB>,Box>: GJK distance.
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting).
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop: loop site uses a __forceinline twin (Q14).
// Q14: the six local reference aliases (rDirection, rShape, rInitial, rShape2, rSimplex, rPoint) come from a /fp:fast
// permuter run; together (not singly) they give the game's operand order in the loop-inlined Dot(d, Translation).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
class Box;
// src: PC_PDB_2019 0x1408cbc50
NiPoint3 CalculateSupport(const Box &arBox, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// Q14: loop-site twin of CalculateSupport<AABB>(SweptShape) above: the game calls the template out of line at the first
// push and inlines it in the loop with a different load/store schedule; __forceinline twin reproduces the loop copy.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.z = arDirection.z > 0.0f ? arShape.mShape.Max.z : arShape.mShape.Min.z;
  kSupport.y = arDirection.y > 0.0f ? arShape.mShape.Max.y : arShape.mShape.Min.y;
  kSupport.x = arDirection.x > 0.0f ? arShape.mShape.Max.x : arShape.mShape.Min.x;
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<AABB> &a, const Second &b, const NiPoint3 &d) {
  const NiPoint3 &rDirection = d;
  const SweptShape<AABB> &rShape = a;
  NiPoint3 p = CalculateSupportLoop(rShape, rDirection);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408eebc0
float CalculateDistance(const SweptShape<AABB> &arShape1, const Box &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  const NiPoint3 &rInitial = NiPoint3_UNIT_X;
  simplex.push_back(Support(arShape1, arShape2, rInitial));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration)
  {
      const Box &rShape2 = arShape2;
      const NiPoint3 point = currentPoint;
      simplex.push_back(SupportLoop(arShape1, rShape2, -point));
      distance = Length(point);
      BSTSmallArray<NiPoint3, 4> &rSimplex = simplex;
      const NiPoint3 &rPoint = point;
      const float projection = Dot(rPoint, rSimplex.back()) / distance;
      minimum = minimum > projection ? minimum : projection;
      if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
        if (UpdateClosestPoint(simplex, currentPoint))
          result = 1;
      }
      else
        result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_149
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408ef0c0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_150 {
// CombatMathUtilities::CalculateDistance<SweptShape<AABB>,Capsule>: GJK distance. Built under /fp:fast.
// Builds on an earlier contributor's exact-size near miss of 2026-12-04 (best_1, one swapped load pair left); the
// final change is the CopyPoint form of the loop-site translation add below.
// Port of the matched SweptShape<AABB>,AABB (0x1408ee6b0) with the Capsule loop twin of the matched Cone/Capsule
// (0x140914fe0); both supports are called out of line at the first push and inlined in the loop.
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting) and the SweptShape<AABB>/Box near miss.
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop via a __forceinline helper (Q14).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float real_38d1b717;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);
// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
// Q14: the loop-site swept support adds the translation through a member-wise copy (the game keeps the translation in
// registers, loaded in the Dot's first-use order y, x, z, and copies the direction for the Dot; a named kT local
// copies the translation instead, and a plain += leaves Translation.x as a memory operand).
inline NiPoint3 CopyPoint(const NiPoint3 &a) { NiPoint3 r(a.x, a.y, a.z); return r; }
template <class T> __forceinline NiPoint3 SweptLoopA(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arShape.Translation, arDirection) > 0.0f)
    kSupport += CopyPoint(arShape.Translation);
  return kSupport;
}
// Q14: the game calls the swept support out of line at the first push and inlines it in the loop;
// __forceinline on this loop-site helper reproduces that.
template <class First, class Second>
__forceinline NiPoint3 SupportLoop(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = SweptLoopA(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408ef0c0
float CalculateDistance(const SweptShape<AABB> &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_150
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408ef6a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_151 {
// CombatMathUtilities::CalculateDistance<SweptShape<AABB>,Cone>: GJK distance.
// Port of the SweptShape<AABB>,Box match at 0x1408eebc0 (same layout; Cone support called out of line at both sites).
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting).
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop: loop site uses a __forceinline twin (Q14).
// Q14: the six local reference aliases (rDirection, rShape, rInitial, rShape2, rSimplex, rPoint) come from a /fp:fast
// permuter run; together (not singly) they give the game's operand order in the loop-inlined Dot(d, Translation).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
class Cone;
// src: PC_PDB_2019 0x1408cb980
NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// Q14: loop-site twin of CalculateSupport<AABB>(SweptShape) above: the game calls the template out of line at the first
// push and inlines it in the loop with a different load/store schedule; __forceinline twin reproduces the loop copy.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.z = arDirection.z > 0.0f ? arShape.mShape.Max.z : arShape.mShape.Min.z;
  kSupport.y = arDirection.y > 0.0f ? arShape.mShape.Max.y : arShape.mShape.Min.y;
  kSupport.x = arDirection.x > 0.0f ? arShape.mShape.Max.x : arShape.mShape.Min.x;
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<AABB> &a, const Second &b, const NiPoint3 &d) {
  const NiPoint3 &rDirection = d;
  const SweptShape<AABB> &rShape = a;
  NiPoint3 p = CalculateSupportLoop(rShape, rDirection);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408ef6a0
float CalculateDistance(const SweptShape<AABB> &arShape1, const Cone &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  const NiPoint3 &rInitial = NiPoint3_UNIT_X;
  simplex.push_back(Support(arShape1, arShape2, rInitial));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration)
  {
      const Cone &rShape2 = arShape2;
      const NiPoint3 point = currentPoint;
      simplex.push_back(SupportLoop(arShape1, rShape2, -point));
      distance = Length(point);
      BSTSmallArray<NiPoint3, 4> &rSimplex = simplex;
      const NiPoint3 &rPoint = point;
      const float projection = Dot(rPoint, rSimplex.back()) / distance;
      minimum = minimum > projection ? minimum : projection;
      if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
        if (UpdateClosestPoint(simplex, currentPoint))
          result = 1;
      }
      else
        result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_151
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408efba0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_152 {
// CombatMathUtilities::CalculateDistance<SweptShape<AABB>,HalfSpace>: GJK distance.
// Port of the SweptShape<AABB>,Box match at 0x1408eebc0 (same layout; HalfSpace support called out of line at both sites).
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting).
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop: loop site uses a __forceinline twin (Q14).
// Q14: the six local reference aliases (rDirection, rShape, rInitial, rShape2, rSimplex, rPoint) come from a /fp:fast
// permuter run; together (not singly) they give the game's operand order in the loop-inlined Dot(d, Translation).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
class HalfSpace;
// src: PC_PDB_2019 0x1408cbe90
NiPoint3 CalculateSupport(const HalfSpace &arHalfSpace, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// Q14: loop-site twin of CalculateSupport<AABB>(SweptShape) above: the game calls the template out of line at the first
// push and inlines it in the loop with a different load/store schedule; __forceinline twin reproduces the loop copy.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.z = arDirection.z > 0.0f ? arShape.mShape.Max.z : arShape.mShape.Min.z;
  kSupport.y = arDirection.y > 0.0f ? arShape.mShape.Max.y : arShape.mShape.Min.y;
  kSupport.x = arDirection.x > 0.0f ? arShape.mShape.Max.x : arShape.mShape.Min.x;
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<AABB> &a, const Second &b, const NiPoint3 &d) {
  const NiPoint3 &rDirection = d;
  const SweptShape<AABB> &rShape = a;
  NiPoint3 p = CalculateSupportLoop(rShape, rDirection);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408efba0
float CalculateDistance(const SweptShape<AABB> &arShape1, const HalfSpace &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  const NiPoint3 &rInitial = NiPoint3_UNIT_X;
  simplex.push_back(Support(arShape1, arShape2, rInitial));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration)
  {
      const HalfSpace &rShape2 = arShape2;
      const NiPoint3 point = currentPoint;
      simplex.push_back(SupportLoop(arShape1, rShape2, -point));
      distance = Length(point);
      BSTSmallArray<NiPoint3, 4> &rSimplex = simplex;
      const NiPoint3 &rPoint = point;
      const float projection = Dot(rPoint, rSimplex.back()) / distance;
      minimum = minimum > projection ? minimum : projection;
      if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
        if (UpdateClosestPoint(simplex, currentPoint))
          result = 1;
      }
      else
        result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_152
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408f00a0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_153 {
// CombatMathUtilities::CalculateDistance<SweptShape<AABB>,Point>: GJK distance.
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting) and the SweptShape<AABB>/Box near miss.
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop: loop site uses a __forceinline twin
// SweptLoop (Q14) with the AABB part member-assigned z,y,x and Translation read once into floats in y,x,z order.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
// Q14: the game calls the swept support out of line at the first push and inlines it in the loop;
// __forceinline on this loop-site helper reproduces that.
// Q14: loop-site twin of CalculateSupport<AABB>(SweptShape) (same result, the game's inlined schedule).
__forceinline NiPoint3 SweptLoop(const SweptShape<AABB> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.z = arDirection.z > 0.0f ? arShape.mShape.Max.z : arShape.mShape.Min.z;
  kSupport.y = arDirection.y > 0.0f ? arShape.mShape.Max.y : arShape.mShape.Min.y;
  kSupport.x = arDirection.x > 0.0f ? arShape.mShape.Max.x : arShape.mShape.Min.x;
  const float fTy = arShape.Translation.y, fTx = arShape.Translation.x, fTz = arShape.Translation.z;
  if (arDirection.x * fTx + arDirection.y * fTy + arDirection.z * fTz > 0.0f) {
    kSupport.x += fTx;
    kSupport.y += fTy;
    kSupport.z += fTz;
  }
  return kSupport;
}
template <class First, class Second>
__forceinline NiPoint3 SupportLoop(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = SweptLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408f00a0
float CalculateDistance(const SweptShape<AABB> &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_153
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408f4290
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_172 {
// CombatMathUtilities::CalculateDistance<SweptShape<Box>,Point>: GJK distance between a swept box and a point.
// Builds on earlier contributors' GJK recipes for this file (Box/AABB, Cone/AABB, Cone/Capsule, SweptShape<AABB>/Box):
// noalias UpdateClosestPoint declaration, support results named before subtracting. Length here is sqrtf(Dot(a, a)).
// The Minkowski support CalculateSupport<First,Second>(a, b, d) is the real template (its SweptShape<Box>,Point instance
// matches its own address 0x140930520 on a local pack); naming the first push's result (kFirst) gives the game's slot.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cbc50
NiPoint3 CalculateSupport(const Box &arBox, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
// src: PC_PDB_2019 0x140930520
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}

// Q14: loop-site twin of the swept support. The game inlines it in the GJK loop with the direction kept in registers
// and multiplied in place by the translation (y,x,z loads, (y+x)+z sum); the plain template above gives another
// schedule there, so this __forceinline twin (statement order + named partial sums, Q14) stands for that one site.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<Box> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kT;
  NiPoint3 kDir = -arDirection;
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, -arDirection);
  kT.y = arShape.Translation.y;
  kT.x = arShape.Translation.x;
  kT.z = arShape.Translation.z;
  kDir.y *= kT.y;
  kDir.x *= kT.x;
  kDir.z *= kT.z;
  float fZ = kDir.z;
  float fDot = kDir.y + kDir.x;
  if (fDot + fZ > 0.0f)
    kSupport += kT;
  return kSupport;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<Box> &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408f4290
float CalculateDistance(const SweptShape<Box> &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 kFirst = CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X);
  simplex.push_back(kFirst);
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_172
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408f8170
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_190 {
// CombatMathUtilities::CalculateDistance<SweptShape<Capsule>,Point>: GJK distance between a swept capsule and a point.
// Port of the matched CalculateDistance<AABB,Capsule> (0x1409084f0) and <Cone,Capsule> by earlier contributors
// (noalias UpdateClosestPoint, support results named, Capsule support inlined in the loop via a __forceinline twin,
// Q14) and the matched CalculateDistance<Capsule,AABB> 0x140910140 / <Capsule,SweptShape<Point>> 0x14090fc10. The first
// push inlines the support difference (the Capsule support stays a call); the loop inlines a swept twin.
// Builds on this account's earlier exact-size 3-row near miss (best_1 of 2026-12-04, worker 6).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

// The Point support builds its result member by member (a plain `return arPoint.m_Point;` leaves the two
// allocator-functor vtable registers r12/r13 swapped: the extra copy lengthens the loop before register allocation).
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) {
  NiPoint3 kResult(arPoint.m_Point.x, arPoint.m_Point.y, arPoint.m_Point.z);
  return kResult;
}

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}
template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection) {
  NiPoint3 p = CalculateSupport(arShape1, arDirection);
  NiPoint3 q = CalculateSupport(arShape2, -arDirection);
  return p - q;
}

// Q14: loop-site twin of the swept support: Capsule support inlined, direction multiplied in place by the translation.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<Capsule> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupportInlined(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}
template <class Second>
__forceinline NiPoint3 SupportInlined(const SweptShape<Capsule> &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408f8170
float CalculateDistance(const SweptShape<Capsule> &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 kFirst = CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X);
  simplex.push_back(kFirst);
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float minimum = 0.0f;
  float distance = FLT_MAX;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_190
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408fc490
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_209 {
// CombatMathUtilities::CalculateDistance<SweptShape<Cone>,Point>: GJK distance between a swept cone and a point.
// Builds on earlier contributors' GJK recipes for this file (Box/AABB, Cone/AABB, Cone/Capsule, SweptShape<AABB>/Box):
// noalias UpdateClosestPoint declaration, support results named before subtracting. Length here is sqrtf(Dot(a, a)).
// The Minkowski support CalculateSupport<First,Second>(a, b, d) is the real template (its SweptShape<Box>,Point instance
// matches its own address 0x140930520 on a local pack); naming the first push's result (kFirst) gives the game's slot.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public ShapeT<Cone> {
public:
  LineSegment Segment;
  float fRadius1;
  float fRadius2;
};

class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cb980
NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

template <class First, class Second>
// src: PC_PDB_2019 0x140930520
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}

// Q14: loop-site twin of the swept support. The game inlines it in the GJK loop with the direction kept in registers
// and multiplied in place by the translation (y,x,z loads, (y+x)+z sum); the plain template above gives another
// schedule there, so this __forceinline twin (statement order + named partial sums, Q14) stands for that one site.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<Cone> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kT;
  NiPoint3 kDir = -arDirection;
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, -arDirection);
  kT.y = arShape.Translation.y;
  kT.x = arShape.Translation.x;
  kT.z = arShape.Translation.z;
  kDir.y *= kT.y;
  kDir.x *= kT.x;
  kDir.z *= kT.z;
  float fZ = kDir.z;
  float fDot = kDir.y + kDir.x;
  if (fDot + fZ > 0.0f)
    kSupport += kT;
  return kSupport;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<Cone> &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1408fc490
float CalculateDistance(const SweptShape<Cone> &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  NiPoint3 kFirst = CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X);
  simplex.push_back(kFirst);
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_209
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140903800
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_242 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,AABB> 0x140903800 (from the matched HalfSpace/AABB siblings).
// Under /fp:fast. Both supports inline; the tolerance is a named constant so it stays a memory operand.
// Builds on an earlier contributor's best attempt of 2026-12-04 (3 rows); the loop-site twin and the while-loop
// form were found with the offline permuter and tidied by hand (statement order / loop form are Q14 debt).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

static const float kTolerance = 0.0001f;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.Position; }
template <class T>
inline NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r = CalculateSupport(arShape.Shape, arDirection);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}

template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
// Q14: loop-site twin of the swept-point support. The game keeps the sweep in registers (x, z loaded before the
// direction is negated, y after) and multiplies copies of the direction by them; the sweep components are named
// float locals read y, x, z and the point is reached through a reference alias (Q14 alias), which gives that schedule.
__forceinline NiPoint3 CalculateSupportLoop(const SweptShape<Point> &arShape, const NiPoint3 &arDirection) {
  const Point &rShape = arShape.Shape;
  NiPoint3 r = CalculateSupport(rShape, arDirection);
  const float fTy = arShape.Sweep.y;
  const float fTx = arShape.Sweep.x;
  const float fTz = arShape.Sweep.z;
  if (arDirection.x * fTx + arDirection.y * fTy + arDirection.z * fTz > 0.0f)
    { r.x += fTx; r.y += fTy; r.z += fTz; }
  return r;
}
template <class Second>
__forceinline NiPoint3 SupportLoop(const SweptShape<Point> &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportLoop(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140903800
float CalculateDistance(const SweptShape<Point> &arShape1, const AABB &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  unsigned iteration = 0;
  while (result == -1 && iteration < 20)
  {
      const NiPoint3 point = currentPoint;
      simplex.push_back(SupportLoop(arShape1, arShape2, -point));
      distance = Length(point);
      const float projection = Dot(point, simplex.back()) / distance;
      // Q14: the max is written as a negated compare (the ?: form leaves 4 rows in the loop).
      if (!(minimum > projection))
        minimum = projection;
      if (distance >= 0.01 && distance >= minimum + distance * kTolerance) {
        if (UpdateClosestPoint(simplex, currentPoint))
          result = 1;
      }
      else
        result = 0;
      ++iteration;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_242
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140903c90
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_243 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,Box>: GJK distance between a swept point and an oriented box.
// Builds on earlier contributors' work on this family: the CalculateDistance<Box,AABB> recipe (__declspec(noalias)
// on the UpdateClosestPoint declaration, support bodies in the same file) and this function's exact-size near miss
// of 2026-12-04 by another contributor, which differed only in which callee-saved register held arShape1.
// Q14 here: CalculateSupport(SweptShape<Point>) reads the point's position through arShape directly, and
// CalculateSupport(Box) reads the half extent twice (see both below).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_3f800000;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
// CalculateSupport(Box): the box centre plus, per axis, the axis scaled by its half extent towards the direction.
// Q14: the half extent is a named local for the x and z products and is read from the box again for the y product
// (operand order extent * axis.y). That is what makes the compiler keep axis.y as a memory operand and copy the
// extent for it, as the game does; one local for all three products multiplies all three rows in place.
// @f4-second-body 0x1408cbc50
// src: PC_PDB_2019 0x1408cbc50
NiPoint3 CalculateSupport(const Box &arBox, const NiPoint3 &arDirection) {
  NiPoint3 r(arBox.Center.x, arBox.Center.y, arBox.Center.z);
  for (int i = 0; i < 3; ++i) {
    const NiPoint3 &axis = Row(arBox.Orientation, i);
    const float s = Sign(Dot(arDirection, axis));
    const float e = (&arBox.HalfExtents.x)[i];
    r += NiPoint3(axis.x * e, (&arBox.HalfExtents.x)[i] * axis.y, axis.z * e) * s;
  }
  return r;
}
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// CalculateSupport(SweptShape<Point>): the point, moved by the sweep when the sweep points along the direction.
// Q14: the point's position is read member by member through arShape here (not through a CalculateSupport(Point)
// helper). The three direct uses of arShape in the loop's inlined copy are what make the compiler keep arShape1 in
// rdi and the iteration counter in esi, as the game does; with a helper call (one use) the two swap.
inline NiPoint3 CalculateSupport(const SweptShape<Point> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r(arShape.Shape.Position.x, arShape.Shape.Position.y, arShape.Shape.Position.z);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}

template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140903c90
float CalculateDistance(const SweptShape<Point> &arShape1, const Box &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(CalculateSupport(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_243
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409040f0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_244 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,Capsule> 0x1409040f0: GJK distance between a swept point and a
// capsule. Built under /fp:fast. Builds on an earlier contributor's best_1 of 2026-12-04 (pair support out of line for
// the first push, __forceinline Capsule twin in the loop, noalias UpdateClosestPoint) and on the matched
// <SweptShape<Point>,HalfSpace> sibling (swept-point support reading the position through arShape directly).
// Q14 debt (found with the offline permuter, then minimised by hand): the loop passes arShape2 through a local
// reference alias, the capsule twin names its axis after unitizing the direction, and its false branch copies the start
// point through CopyPoint. Each is needed: without them the zero constant and the point move to other xmm registers,
// or the capsule's start point is not kept in registers across the branch.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float real_38d1b717;
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};

class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
// Q14: the point's position is read member by member through arShape (not through a CalculateSupport(Point)
// helper), as in the matched <SweptShape<Point>,HalfSpace> sibling; it keeps arShape1 in rdi and result in sil.
inline NiPoint3 CalculateSupport(const SweptShape<Point> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r(arShape.Shape.Position.x, arShape.Shape.Position.y, arShape.Shape.Position.z);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}
template <class First, class Second>
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1409040f0
float CalculateDistance(const SweptShape<Point> &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    const Capsule &rShape2 = arShape2;
    simplex.push_back(SupportInlined(arShape1, rShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_244
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140904620
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_245 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,Cone>: GJK distance between a swept point and a cone.
// Builds on earlier contributors' work on this family: the CalculateDistance<Box,AABB> recipe (__declspec(noalias)
// on the UpdateClosestPoint declaration, support bodies in the same file), the matched CalculateSupport(Cone) body
// (direction copied member-wise in y,x,z statement order, Q14: statement order) and this function's own exact-size
// near miss of 2026-12-04, which differed only in which callee-saved register held arShape1.
// Q14 here: CalculateSupport(SweptShape<Point>) reads the point's position through arShape directly (see below).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const float real_358637bd;
extern const float real_3f800000;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public ShapeT<Cone> {
public:
  LineSegment Segment;
  float fRadius1;
  float fRadius2;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
// @f4-second-body 0x1408cb980
// src: PC_PDB_2019 0x1408cb980
NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCone.Segment.Direction;
  NiPoint3 kDir;
  kDir.y = arDirection.y;
  kDir.x = arDirection.x;
  kDir.z = arDirection.z;
  NiPoint3 kNormal = Cross(Cross(kAxis, kDir), kAxis);
  Unitize(kNormal);
  NiPoint3 kPoint1 = arCone.Segment.Start + kNormal * arCone.fRadius1;
  NiPoint3 kPoint2 = (arCone.Segment.Start + arCone.Segment.Direction) + kNormal * arCone.fRadius2;
  const NiPoint3 &kResult = Dot(arDirection, kPoint2 - kPoint1) < 0.0f ? kPoint1 : kPoint2;
  return kResult;
}
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// CalculateSupport(SweptShape<Point>): the point, moved by the sweep when the sweep points along the direction.
// Q14: the point's position is read member by member through arShape here (not through a CalculateSupport(Point)
// helper). The three direct uses of arShape in the loop's inlined copy are what make the compiler keep arShape1 in
// rdi and the iteration counter in esi, as the game does; with a helper call (one use) the two swap.
inline NiPoint3 CalculateSupport(const SweptShape<Point> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r(arShape.Shape.Position.x, arShape.Shape.Position.y, arShape.Shape.Position.z);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}

template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140904620
float CalculateDistance(const SweptShape<Point> &arShape1, const Cone &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(CalculateSupport(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_245
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140904a80
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_246 {
// CombatMathUtilities::CalculateDistance<SweptShape<Point>,HalfSpace>: GJK distance between a swept point and a half space.
// Builds on another contributor's exact-size near miss of 2026-12-04 (only the callee-saved register of arShape1 and
// of the loop counter were swapped) and on the matched <SweptShape<Point>,Box> sibling. Built with /fp:fast.
// Used here: __declspec(noalias) on the CalculateSupport(HalfSpace) and UpdateClosestPoint declarations (as in the
// matched CalculateDistance<Box,AABB>), and Q14: CalculateSupport(SweptShape<Point>) reads the point's position
// through arShape directly (see below).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  NiPoint3 Normal;
  float Distance;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};
extern const float real_3f800000;
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// CalculateSupport(SweptShape<Point>): the point, moved by the sweep when the sweep points along the direction.
// Q14: the point's position is read member by member through arShape here (not through a CalculateSupport(Point)
// helper). The three direct uses of arShape in the loop's inlined copy are what make the compiler keep arShape1 in
// rdi and the iteration counter in esi, as the game does; with a helper call (one use) the two swap.
inline NiPoint3 CalculateSupport(const SweptShape<Point> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r(arShape.Shape.Position.x, arShape.Shape.Position.y, arShape.Shape.Position.z);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}

template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140904a80
float CalculateDistance(const SweptShape<Point> &arShape1, const HalfSpace &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(CalculateSupport(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_246
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140907c40
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_260 {
// CombatMathUtilities::CalculateDistance<AABB,SweptShape<Point> >: GJK distance.
// Port of the matched SweptShape<AABB>,SweptShape<Point> (0x1408ee1e0); the first push calls the support difference
// CalculateSupport<AABB,SweptShape<Point> > (0x140939700) out of line; the loop inlines both supports.
// Builds on the Cone/AABB and Box/AABB recipes by earlier contributors (noalias UpdateClosestPoint declaration,
// both support results named before subtracting) and the SweptShape<AABB>/Box near miss.
// CalculateSupport<AABB>(SweptShape) matches its own address 0x1409382c0 on a local pack (AABB ctor form + operator+=);
// the game calls it out of line at the first push and inlines it in the loop via a __forceinline helper (Q14).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

// src: PC_PDB_2019 0x1409382c0
template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}

// src: PC_PDB_2019 0x140939700
template <class First, class Second>
NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection);
// Q14: loop-site twins of CalculateSupport(SweptShape) (same results, the game's inlined schedule): Point part
// member-copied x,y,z; Translation read once into floats in y,x,z order.
template <class T> __forceinline NiPoint3 SweptLoopB(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport;
  kSupport.x = arShape.mShape.m_Point.x;
  kSupport.y = arShape.mShape.m_Point.y;
  kSupport.z = arShape.mShape.m_Point.z;
  const float fTy = arShape.Translation.y, fTx = arShape.Translation.x, fTz = arShape.Translation.z;
  if (arDirection.x * fTx + arDirection.y * fTy + arDirection.z * fTz > 0.0f) {
    kSupport.x += fTx;
    kSupport.y += fTy;
    kSupport.z += fTz;
  }
  return kSupport;
}
// Q14: the game calls the swept support out of line at the first push and inlines it in the loop;
// __forceinline on this loop-site helper reproduces that.
template <class First, class Second>
__forceinline NiPoint3 SupportLoop(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = SweptLoopB(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140907c40
float CalculateDistance(const AABB &arShape1, const SweptShape<Point> &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportLoop(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_260
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409080c0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Box {
// CombatMathUtilities::CalculateDistance<AABB,Box> 0x1409080c0
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public ShapeT<Box> {
public:
  NiPoint3 Normal;
  float Distance;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
extern const float real_3f800000;
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
__declspec(noalias) NiPoint3 CalculateSupport(const Box &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d);
template <class First, class Second>
inline NiPoint3 Support2(const First &a, const Second &b, const NiPoint3 &d) {
  const float x = d.x, y = d.y, z = d.z;
  NiPoint3 p = CalculateSupport(a, d);
  return p - CalculateSupport(b, NiPoint3(-x, -y, -z));
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1409080c0
float CalculateDistance(const AABB &arShape1, const Box &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(Support(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Box
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409084f0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Capsule {
// CombatMathUtilities::CalculateDistance<AABB,Capsule>: GJK distance between a box and a capsule.
// Port of the matched CalculateDistance<Cone,Capsule> by an earlier contributor (noalias UpdateClosestPoint, both
// support results named, Capsule support inlined in the loop via a __forceinline twin, Q14). The first push calls
// CalculateSupport<AABB,Capsule> (0x140939900, the support difference) out of line.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float real_38d1b717;
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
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
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}
// src: PC_PDB_2019 0x140939900
template <class First, class Second>
NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection);

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1409084f0
float CalculateDistance(const AABB &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Capsule
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409089e0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Cone {
// CombatMathUtilities::CalculateDistance<AABB,Cone> 0x1409089e0
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Cone : public ShapeT<Cone> {
public:
  NiPoint3 Normal;
  float Distance;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
extern const float real_3f800000;
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
__declspec(noalias) NiPoint3 CalculateSupport(const Cone &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d);
template <class First, class Second>
inline NiPoint3 Support2(const First &a, const Second &b, const NiPoint3 &d) {
  const float x = d.x, y = d.y, z = d.z;
  NiPoint3 p = CalculateSupport(a, d);
  return p - CalculateSupport(b, NiPoint3(-x, -y, -z));
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1409089e0
float CalculateDistance(const AABB &arShape1, const Cone &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(Support(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Cone
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140908e10
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_HalfSpace {
// CombatMathUtilities::CalculateDistance<AABB,HalfSpace> 0x140908e10
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  NiPoint3 Normal;
  float Distance;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
extern const float real_3f800000;
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d);
template <class First, class Second>
inline NiPoint3 Support2(const First &a, const Second &b, const NiPoint3 &d) {
  const float x = d.x, y = d.y, z = d.z;
  NiPoint3 p = CalculateSupport(a, d);
  return p - CalculateSupport(b, NiPoint3(-x, -y, -z));
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140908e10
float CalculateDistance(const AABB &arShape1, const HalfSpace &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(Support(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_HalfSpace
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14090c420
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_AABB {
// 0x14090c420 CombatMathUtilities::CalculateDistance<Box,AABB> -- CHECKPOINT (worker 6, H086, kit 2026-12-03.2)
// f4check MATCH (/fp:fast) with: UpdateClosestPoint 0x1408cc960 as a plain DECLARATION with __declspec(noalias)
// (allowed since 2026-12-03; replaces the old stand-in body) + CalculateSupport(Box) 0x1408cbc50 BODY in the TU.
// noalias on CalculateSupport alone does NOT work: the compiler still assumes the callee may write *arDirection
// ([rsp+0x30]) and reloads it, so -point is not kept in xmm6-8 across the call. The body below is a near miss of
// 0x1408cbc50 (not exact), so this file is NOT submittable until it is replaced by the game-exact body.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
extern const float real_3f800000;
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
// NEAR-MISS RECONSTRUCTION of 0x1408cbc50 (564 vs 569 B, 72 rows under /fp:fast: register choice of row0.y and
// the z,x,y store order differ). NOT yet the game's body: needs the exact body before this can be submitted.
// @f4-second-body 0x1408cbc50
// src: PC_PDB_2019 0x1408cbc50
NiPoint3 CalculateSupport(const Box &arBox, const NiPoint3 &arDirection) {
  NiPoint3 r(arBox.Center.x, arBox.Center.y, arBox.Center.z);
  for (int i = 0; i < 3; ++i) {
    const NiPoint3 &axis = Row(arBox.Orientation, i);
    const float s = Sign(Dot(arDirection, axis));
    r += axis * (&arBox.HalfExtents.x)[i] * s;
  }
  return r;
}
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  return p - CalculateSupport(b, -d);
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x14090c420
float CalculateDistance(const Box &arShape1, const AABB &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(Support(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_AABB
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14090c880
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Capsule {
// CombatMathUtilities::CalculateDistance<Box,Capsule>: GJK distance between an oriented box and a capsule.
// Builds on an earlier contributor's CalculateDistance<Box,AABB> recipe (noalias UpdateClosestPoint declaration +
// the support functions' bodies in the same file, as the game built CombatMathUtilities.cpp whole) and on the
// matched CalculateDistance<Cone,AABB>. Uses __declspec(noalias) on the UpdateClosestPoint declaration; in
// CalculateSupport(Cone) the direction is copied member-wise in y,x,z statement order (Q14: statement order).
// Q14: Length is written y*y + x*x + z*z (gives the game's square order under /fp:fast); the support results are
// named before the subtraction; the game inlines CalculateSupport(Capsule) only at the loop's call (a __forceinline
// twin stands for that site, see below).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float real_38d1b717;
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class Box : public ShapeT<Box> {
public:
  NiMatrix3 Orientation;
  NiPoint3 Center, HalfExtents;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
// CalculateSupport(Box): the box centre plus, per axis, the axis scaled by its half extent towards the direction.
// Q14: the half extent is a named local for the x and z products and is read from the box again for the y product
// (operand order extent * axis.y). That is what makes the compiler keep axis.y as a memory operand and copy the
// extent for it, as the game does; one local for all three products multiplies all three rows in place.
// @f4-second-body 0x1408cbc50
// src: PC_PDB_2019 0x1408cbc50
NiPoint3 CalculateSupport(const Box &arBox, const NiPoint3 &arDirection) {
  NiPoint3 r(arBox.Center.x, arBox.Center.y, arBox.Center.z);
  for (int i = 0; i < 3; ++i) {
    const NiPoint3 &axis = Row(arBox.Orientation, i);
    const float s = Sign(Dot(arDirection, axis));
    const float e = (&arBox.HalfExtents.x)[i];
    r += NiPoint3(axis.x * e, (&arBox.HalfExtents.x)[i] * axis.y, axis.z * e) * s;
  }
  return r;
}
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// @f4-second-body 0x1408cb860
// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir = arDirection;
  UnitizeYX(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x14090c880
float CalculateDistance(const Box &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Capsule
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14090fc10
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_285 {
// CombatMathUtilities::CalculateDistance<Capsule,SweptShape<Point>>: GJK distance between a capsule and a swept point.
// Port of the matched CalculateDistance<AABB,Capsule> (0x1409084f0) and <Cone,Capsule> by earlier contributors
// (noalias UpdateClosestPoint, support results named, Capsule support inlined in the loop via a __forceinline twin,
// Q14) and the matched CalculateDistance<Capsule,AABB> 0x140910140. The first push calls the support difference
// CalculateSupport<Capsule,SweptShape<Point>> (0x14093c240) out of line, so the template is only declared here.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }

template <class T> NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  if (Dot(arDirection, arShape.Translation) > 0.0f)
    kSupport += arShape.Translation;
  return kSupport;
}
// src: PC_PDB_2019 0x14093c240
template <class First, class Second>
NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection);

template <class Second>
__forceinline NiPoint3 SupportInlined(const Capsule &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportInlined(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x14090fc10
float CalculateDistance(const Capsule &arShape1, const SweptShape<Point> &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float minimum = 0.0f;
  float distance = FLT_MAX;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_285
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140910140
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_AABB {
// CombatMathUtilities::CalculateDistance<Capsule,AABB>: GJK distance between a capsule and a box.
// Port of the matched CalculateDistance<AABB,Capsule> (0x1409084f0) and <Cone,Capsule> by earlier contributors
// (noalias UpdateClosestPoint, support results named, Capsule support inlined in the loop via a __forceinline twin,
// Q14). Here the first push inlines the support difference: the Capsule support is called, the AABB one inlined.
// Register choices (found with a source permuter): the AABB support reads d.z into a local first, the loop point is
// built member-wise from currentPoint, and the capsule end point is a plain Start + Direction.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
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
};
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection);

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  const float fZ = d.z;
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  fZ > 0.0f ? a.Max.z : a.Min.z);
}
template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &arShape1, const Second &arShape2, const NiPoint3 &arDirection) {
  NiPoint3 p = CalculateSupport(arShape1, arDirection);
  NiPoint3 q = CalculateSupport(arShape2, -arDirection);
  return p - q;
}

template <class Second>
__forceinline NiPoint3 SupportInlined(const Capsule &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupportInlined(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140910140
float CalculateDistance(const Capsule &arShape1, const AABB &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point(currentPoint.x, currentPoint.y, currentPoint.z);
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_AABB
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140914750
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_AABB {
// CombatMathUtilities::CalculateDistance<Cone,AABB>: GJK distance between a cone and an AABB (twin of the Box version).
// Builds on an earlier contributor's CalculateDistance<Box,AABB> recipe (noalias UpdateClosestPoint declaration +
// the support function's body in the same file, as the game built CombatMathUtilities.cpp whole).
// Uses __declspec(noalias) on the UpdateClosestPoint declaration and, in CalculateSupport(Cone), the direction copied
// member-wise in y,x,z statement order (Q14: statement order, needed for the load order of the game's body).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const float real_38d1b717;
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public ShapeT<Cone> {
public:
  LineSegment Segment;
  float fRadius1;
  float fRadius2;
};

class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
// @f4-second-body 0x1408cb980
// src: PC_PDB_2019 0x1408cb980
NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCone.Segment.Direction;
  NiPoint3 kDir;
  kDir.y = arDirection.y;
  kDir.x = arDirection.x;
  kDir.z = arDirection.z;
  NiPoint3 kNormal = Cross(Cross(kAxis, kDir), kAxis);
  Unitize(kNormal);
  NiPoint3 kPoint1 = arCone.Segment.Start + kNormal * arCone.fRadius1;
  NiPoint3 kPoint2 = (arCone.Segment.Start + arCone.Segment.Direction) + kNormal * arCone.fRadius2;
  const NiPoint3 &kResult = Dot(arDirection, kPoint2 - kPoint1) < 0.0f ? kPoint1 : kPoint2;
  return kResult;
}
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  return p - CalculateSupport(b, -d);
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140914750
float CalculateDistance(const Cone &arShape1, const AABB &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(Support(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_AABB
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140914fe0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Capsule {
// CombatMathUtilities::CalculateDistance<Cone,Capsule>: GJK distance between a cone and a capsule.
// Builds on an earlier contributor's CalculateDistance<Box,AABB> recipe (noalias UpdateClosestPoint declaration +
// the support functions' bodies in the same file, as the game built CombatMathUtilities.cpp whole) and on the
// matched CalculateDistance<Cone,AABB>. Uses __declspec(noalias) on the UpdateClosestPoint declaration; in
// CalculateSupport(Cone) the direction is copied member-wise in y,x,z statement order (Q14: statement order).
// Q14: Length is written y*y + x*x + z*z (gives the game's square order under /fp:fast); the support results are
// named before the subtraction; the game inlines CalculateSupport(Capsule) only at the loop's call (a __forceinline
// twin stands for that site, see below).
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float real_38d1b717;
extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class Cone : public ShapeT<Cone> {
public:
  LineSegment Segment;
  float fRadius1;
  float fRadius2;
};

class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
// @f4-second-body 0x1408cb980
// src: PC_PDB_2019 0x1408cb980
NiPoint3 CalculateSupport(const Cone &arCone, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCone.Segment.Direction;
  NiPoint3 kDir;
  kDir.y = arDirection.y;
  kDir.x = arDirection.x;
  kDir.z = arDirection.z;
  NiPoint3 kNormal = Cross(Cross(kAxis, kDir), kAxis);
  Unitize(kNormal);
  NiPoint3 kPoint1 = arCone.Segment.Start + kNormal * arCone.fRadius1;
  NiPoint3 kPoint2 = (arCone.Segment.Start + arCone.Segment.Direction) + kNormal * arCone.fRadius2;
  const NiPoint3 &kResult = Dot(arDirection, kPoint2 - kPoint1) < 0.0f ? kPoint1 : kPoint2;
  return kResult;
}
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// @f4-second-body 0x1408cb860
// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir = arDirection;
  UnitizeYX(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupportInlined(b, -d);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140914fe0
float CalculateDistance(const Cone &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Capsule
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140918b50
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_AABB {
// CombatMathUtilities::CalculateDistance<HalfSpace,AABB> 0x140918b50, ported from the Box twin 0x14090c420.
// Under /fp:fast. CalculateSupport(HalfSpace) 0x1408cbe90 is only declared; Support2 copies the direction
// into locals before the out-of-line call so the negated direction stays in registers (loop body), while the
// first call keeps Support() and reloads the constant direction after the call.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  NiPoint3 Normal;
  float Distance;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
extern const float real_3f800000;
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  return p - CalculateSupport(b, -d);
}
template <class First, class Second>
inline NiPoint3 Support2(const First &a, const Second &b, const NiPoint3 &d) {
  const float x = d.x, y = d.y, z = d.z;
  NiPoint3 p = CalculateSupport(a, d);
  return p - CalculateSupport(b, NiPoint3(-x, -y, -z));
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140918b50
float CalculateDistance(const HalfSpace &arShape1, const AABB &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(Support2(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_AABB
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409193e0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_Capsule {
// CombatMathUtilities::CalculateDistance<HalfSpace,Capsule> 0x1409193e0, ported from the verified Cone/Capsule twin
// 0x140914fe0. CalculateSupport(HalfSpace) 0x1408cbe90 is declared __declspec(noalias) (Q14: lets the direction stay in
// registers across the call); the loop support copies the direction into locals before the call and negates after it.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(a.y * a.y + a.x * a.x + a.z * a.z); }

extern const float real_3f800000;
extern const float real_358637bd;
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z); }
inline NiPoint3 operator*(const NiPoint3 &a, float s) { return NiPoint3(a.x * s, a.y * s, a.z * s); }
inline NiPoint3 Cross(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline void Unitize(NiPoint3 &a) {
  float fLength = Length(a);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

inline void UnitizeYX(NiPoint3 &a) {
  float fLength = sqrtf(a.y * a.y + a.x * a.x + a.z * a.z);
  if (fLength > real_358637bd) {
    float fRecip = real_3f800000 / fLength;
    a.x *= fRecip;
    a.y *= fRecip;
    a.z *= fRecip;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline NiPoint3 CopyPoint(const NiPoint3 &a) {
  NiPoint3 r(a.x, a.y, a.z);
  return r;
}

extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
// LineSegment field names inferred from use (offsets 0x0 start point, 0xC direction).
class LineSegment {
public:
  NiPoint3 Start;
  NiPoint3 Direction;
  float fLength;
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  NiPoint3 Normal;
  float Distance;
};

class Capsule : public ShapeT<Capsule> {
public:
  LineSegment Segment;
  float fRadius;
};
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

// @f4-second-body 0x1408cb860
// src: PC_PDB_2019 0x1408cb860
NiPoint3 CalculateSupport(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir = arDirection;
  UnitizeYX(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? NiPoint3(arCapsule.Segment.Direction.x + arCapsule.Segment.Start.x, arCapsule.Segment.Direction.y + arCapsule.Segment.Start.y, arCapsule.Segment.Direction.z + arCapsule.Segment.Start.z) : CopyPoint(arCapsule.Segment.Start)) + kDir * arCapsule.fRadius;
}

// Q14: the game inlines CalculateSupport(Capsule) in the GJK loop only (its first call stays a call); a
// __forceinline twin of the same body stands for that one inlined site.
__forceinline NiPoint3 CalculateSupportInlined(const Capsule &arCapsule, const NiPoint3 &arDirection) {
  const NiPoint3 &kAxis = arCapsule.Segment.Direction;
  NiPoint3 kDir(arDirection.x, arDirection.y, arDirection.z);
  Unitize(kDir);
  return (Dot(kDir, kAxis) > 0.0f ? arCapsule.Segment.Start + arCapsule.Segment.Direction : NiPoint3(arCapsule.Segment.Start.x, arCapsule.Segment.Start.y, arCapsule.Segment.Start.z)) + kDir * arCapsule.fRadius;
}

template <class First>
__forceinline NiPoint3 SupportInlined(const First &a, const Capsule &b, const NiPoint3 &d) {
  const float x = d.x, y = d.y, z = d.z;
  NiPoint3 p = CalculateSupport(a, d);
  const NiPoint3 nd(-x, -y, -z);
  NiPoint3 q = CalculateSupportInlined(b, nd);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x1409193e0
float CalculateDistance(const HalfSpace &arShape1, const Capsule &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(Support(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(SupportInlined(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * 0.0001f) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_HalfSpace_CombatMathUtilities_Capsule
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140919d70
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Point {
// CombatMathUtilities::CalculateDistance<Point,Point> 0x140919d70 (from the matched HalfSpace/AABB siblings).
// Under /fp:fast. Both supports inline; the tolerance is a named constant so it stays a memory operand.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

static const float kTolerance = 0.0001f;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  NiPoint3 Normal;
  float Distance;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};
extern const float real_3f800000;
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.Position; }
template <class T>
inline NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r = CalculateSupport(arShape.Shape, arDirection);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 Support2(const First &a, const Second &b, const NiPoint3 &d) {
  const float x = d.x, y = d.y, z = d.z;
  NiPoint3 p = CalculateSupport(a, d);
  return p - CalculateSupport(b, NiPoint3(-x, -y, -z));
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x140919d70
float CalculateDistance(const Point &arShape1, const Point &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(CalculateSupport(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * kTolerance) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Point
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14091ca40
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_324 {
// CombatMathUtilities::CalculateDistance<Point,SweptShape<Point>> 0x14091ca40 (from the matched HalfSpace/AABB siblings).
// Under /fp:fast. Both supports inline; the tolerance is a named constant so it stays a memory operand.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float Length(const NiPoint3 &a) { return sqrtf(Dot(a, a)); }

static const float kTolerance = 0.0001f;
extern const NiPoint3 NiPoint3_UNIT_X;
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void Deallocate();
  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;

  BSTSmallArrayHeapAllocator() {
    ExtendedBuffer.allocator.uiAllocSize = 0;
    ExtendedBuffer.allocator.uiUsingInternalBuffer = 1;
  }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
  void push_back(const T &value) {
    struct AllocatorFunctor {
      const void **vtable;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        ExtendedBuffer.allocator.uiAllocSize, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (data() + index) T(value);
  }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class __declspec(align(16)) NiMatrix3 {
public:
  float m_pEntry[3][4];
};
class HalfSpace : public ShapeT<HalfSpace> {
public:
  NiPoint3 Normal;
  float Distance;
};
class AABB : public ShapeT<AABB> {
public:
  NiPoint3 Min;
  NiPoint3 Max;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T Shape;
  NiPoint3 Sweep;
};
extern const float real_3f800000;
extern const float real_bf800000;
inline float Sign(float v) { return v > 0.0f ? real_3f800000 : (v < 0.0f ? real_bf800000 : 0.0f); }
inline NiPoint3 operator*(const NiPoint3 &a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline const NiPoint3 &Row(const NiMatrix3 &m, int i) { return *reinterpret_cast<const NiPoint3 *>(m.m_pEntry[i]); }
__declspec(noalias) NiPoint3 CalculateSupport(const HalfSpace &arShape, const NiPoint3 &arDirection);
// src: PC_PDB_2019 0x1408cc960
__declspec(noalias) bool UpdateClosestPoint(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arPoint);

inline NiPoint3 CalculateSupport(const AABB &a, const NiPoint3 &d) {
  return NiPoint3(d.x > 0.0f ? a.Max.x : a.Min.x, d.y > 0.0f ? a.Max.y : a.Min.y,
                  d.z > 0.0f ? a.Max.z : a.Min.z);
}
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.Position; }
template <class T>
inline NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 r = CalculateSupport(arShape.Shape, arDirection);
  if (Dot(arShape.Sweep, arDirection) > 0.0f)
    r += arShape.Sweep;
  return r;
}

template <class First, class Second>
inline NiPoint3 Support(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 CalculateSupport(const First &a, const Second &b, const NiPoint3 &d) {
  NiPoint3 p = CalculateSupport(a, d);
  NiPoint3 q = CalculateSupport(b, -d);
  return p - q;
}
template <class First, class Second>
inline NiPoint3 Support2(const First &a, const Second &b, const NiPoint3 &d) {
  const float x = d.x, y = d.y, z = d.z;
  NiPoint3 p = CalculateSupport(a, d);
  return p - CalculateSupport(b, NiPoint3(-x, -y, -z));
}
template <class First, class Second>
float CalculateDistance(const First &, const Second &);

template <>
// src: PC_PDB_2019 0x14091ca40
float CalculateDistance(const Point &arShape1, const SweptShape<Point> &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.push_back(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  signed char result = -1;
  NiPoint3 currentPoint = simplex.back();
  float distance = FLT_MAX;
  float minimum = 0.0f;
  for (unsigned iteration = 0; result == -1 && iteration < 20; ++iteration) {
    const NiPoint3 point = currentPoint;
    simplex.push_back(CalculateSupport(arShape1, arShape2, -point));
    distance = Length(point);
    const float projection = Dot(point, simplex.back()) / distance;
    minimum = minimum > projection ? minimum : projection;
    if (distance >= 0.01 && distance >= minimum + distance * kTolerance) {
      if (UpdateClosestPoint(simplex, currentPoint))
        result = 1;
    } else
      result = 0;
  }
  if (!(result < 1 && distance > 0.01))
    distance = 0.0f;
  if (simplex.data()) {
    simplex.ExtendedBuffer.allocator.Deallocate();
    simplex.size = 0;
  }
  BSTArrayBase_dtor(&simplex);
  return distance;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_324
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140949b60
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_61 {
// CombatMathUtilities::CheckIntersection<SweptShape<SweptShape<Capsule>>,Point>: GJK intersection test.
// Port of the CheckIntersection<Capsule,Sphere> near miss (itself from an earlier contributor's exact-size attempt of
// 2026-11-27) with the swept support recipe. Q14: __forceinline loop twins (SupportLoop); throw() on externs.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 CopyPoint(const NiPoint3 &a) { return NiPoint3(a.x, a.y, a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline NiPoint3 operator*(const NiPoint3 &a, float scale) {
  NiPoint3 p(a.x, a.y, a.z);
  p.x *= scale;
  p.y *= scale;
  p.z *= scale;
  return p;
}
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  NiPoint3 result(a.x, a.y, a.z);
  result.x -= b.x;
  result.y -= b.y;
  result.z -= b.z;
  return result;
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
// Capsule-support unitize: x is divided by the length, y and z use the reciprocal (under /fp:fast the game
// copies the reciprocal for the x product).
inline void UnitizeC(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x /= length;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline void Unitize(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x *= inverse;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 m_Point;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.m_Point; }
class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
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

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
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
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit = CopyPoint(d);
  UnitizeC(unit);
  return (Dot(unit, c.segment.direction) > 0.0f ? c.segment.End()
                                               : NiPoint3(c.segment.start.x, c.segment.start.y, c.segment.start.z)) +
         unit * c.radius;
}

static __forceinline NiPoint3 SupportLoop(const Capsule &c, const NiPoint3 &d) { return Support(c, d); }
__forceinline float DotS(const NiPoint3 &a, const NiPoint3 &b) { float fY = a.y * b.y; return a.x * b.x + fY + a.z * b.z; }
template <class T> __forceinline NiPoint3 SupportLoop(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = SupportLoop(arShape.mShape, arDirection);
  const NiPoint3 &kT = arShape.Translation;
  if (DotS(arDirection, kT) > 0.0f)
    kSupport += kT;
  return kSupport;
}

extern NiPoint3 CalculateSupport(const SweptShape<SweptShape<Capsule> > &, const Point &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140949b60
bool CheckIntersection<SweptShape<SweptShape<Capsule> >, Point>(const SweptShape<SweptShape<Capsule> > &arShape1,
                                     const Point &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = SupportLoop(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(Dot(simplex.Back(), dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_61
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140972f50
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_291 {
// CombatMathUtilities::CheckIntersection<Capsule,SweptShape<Point>>: GJK intersection test (capsule vs swept point).
// Port of the CheckIntersection<Capsule,Sphere> near miss (itself from an earlier contributor's exact-size attempt of
// 2026-11-27) with the swept support recipe of the CombatMath family. Q14: __forceinline loop twin; throw() on externs.
#define NIPOINT3_SPECIAL_MEMBERS

inline NiPoint3 CopyPoint(const NiPoint3 &a) { return NiPoint3(a.x, a.y, a.z); }
inline float Dot(const NiPoint3 &a, const NiPoint3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline NiPoint3 operator*(const NiPoint3 &a, float scale) {
  NiPoint3 p(a.x, a.y, a.z);
  p.x *= scale;
  p.y *= scale;
  p.z *= scale;
  return p;
}
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator-(const NiPoint3 &a, const NiPoint3 &b) {
  NiPoint3 result(a.x, a.y, a.z);
  result.x -= b.x;
  result.y -= b.y;
  result.z -= b.z;
  return result;
}
inline NiPoint3 operator-(const NiPoint3 &a) { return NiPoint3(-a.x, -a.y, -a.z); }
// Capsule-support unitize: x is divided by the length, y and z use the reciprocal (under /fp:fast the game
// copies the reciprocal for the x product).
inline void UnitizeC(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x /= length;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}
inline void Unitize(NiPoint3 &a) {
  float length = sqrtf(Dot(a, a));
  if (length > 0.000001f) {
    const float inverse = 1.0f / length;
    a.x *= inverse;
    a.y *= inverse;
    a.z *= inverse;
  } else {
    a.x = 0.0f;
    a.y = 0.0f;
    a.z = 0.0f;
  }
}

namespace CombatMathUtilities {
template <class T> class ShapeT {
public:
  unsigned int shapeType;
};
class Point : public ShapeT<Point> {
public:
  NiPoint3 Position;
};
template <class T> class SweptShape : public ShapeT<SweptShape<T> > {
public:
  T mShape;
  NiPoint3 Translation;
};
inline NiPoint3 &operator+=(NiPoint3 &a, const NiPoint3 &b) { a.x += b.x; a.y += b.y; a.z += b.z; return a; }
inline NiPoint3 CalculateSupport(const Point &arPoint, const NiPoint3 &) { return arPoint.Position; }
template <class T> inline NiPoint3 CalculateSupport(const SweptShape<T> &arShape, const NiPoint3 &arDirection) {
  NiPoint3 kSupport = CalculateSupport(arShape.mShape, arDirection);
  const NiPoint3 &kT = arShape.Translation;
  if (Dot(arDirection, kT) > 0.0f)
    kSupport += kT;
  return kSupport;
}

class Capsule {
public:
  unsigned int shapeType;
  struct LineSegment {
    NiPoint3 start, direction;
    float lengthSquared;
    const NiPoint3 &Start() const { return start; }
    NiPoint3 End() const { return start + direction; }
  } segment;
  float radius;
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

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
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
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
        capacity, 12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern bool CombatMathUtilities_UpdateSimplex(Simplex &arSimplex, NiPoint3 &arDirection) throw();
extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
static __forceinline NiPoint3 Support(const Capsule &c, const NiPoint3 &d) {
  NiPoint3 unit = CopyPoint(d);
  UnitizeC(unit);
  const NiPoint3 &kAxis = c.segment.direction;
  return (Dot(unit, kAxis) > 0.0f ? c.segment.start + c.segment.direction : NiPoint3(c.segment.start.x, c.segment.start.y, c.segment.start.z)) + unit * c.radius;
}

extern NiPoint3 CalculateSupport(const Capsule &, const SweptShape<Point> &, const NiPoint3 &) throw();

template <class A, class B> bool CheckIntersection(const A &, const B &);

template <>
// src: PC_PDB_2019 0x140972f50
bool CheckIntersection<Capsule, SweptShape<Point> >(const Capsule &arShape1,
                                     const SweptShape<Point> &arShape2) {
  Simplex simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 point = Support(arShape1, dir);
    NiPoint3 opposite = CalculateSupport(arShape2, -dir);
    simplex.Push(point - opposite);
    if (!(Dot(simplex.Back(), dir) >= 0.0f))
      result = 0;
    else if (CombatMathUtilities_UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_291
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
