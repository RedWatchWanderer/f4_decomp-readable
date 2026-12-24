// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1408c8a60
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateClosestPoint2D {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

namespace CombatMathUtilities {

// src: PC_PDB_2019 0x1408c8a60, Game/AI/Combat/CombatMathUtilities.cpp
class LineSegment {
public:
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;
};

// src: PC_PDB_2019 0x1408c8a60
void CalculateClosestPoint2D(const LineSegment& arSegment, const NiPoint3& arPoint, NiPoint3& arClosestPoint)
{
    const NiPoint3& start = arSegment.Start;
    const NiPoint3& vector = arSegment.Vector;
    const auto dot2D = [](const NiPoint3& left, const NiPoint3& right) {
        return left.x * right.x + left.y * right.y;
    };
    const NiPoint3 offset(arPoint.x - start.x, arPoint.y - start.y, 0.0f);
    const float projection = dot2D(vector, offset);
    const float squaredLength = dot2D(vector, vector);

    if (!(projection > 0.0f)) {
        arClosestPoint.x = start.x;
        arClosestPoint.y = start.y;
        arClosestPoint.z = start.z;
        return;
    }
    if (projection >= squaredLength) {
        NiPoint3 end(vector.x, vector.y, vector.z);
        end += start;
        arClosestPoint = end;
        return;
    }

    const float fraction = projection / squaredLength;
    NiPoint3 scaled = vector * fraction;
    arClosestPoint = start + scaled;
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CalculateClosestPoint2D
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140958620
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_150 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

static inline float Dot(const NiPoint3 &a, const NiPoint3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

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
class AABB : public Shape {
public:
  NiPoint3 Min, Max;
  NiPoint3 Support(const NiPoint3 &dir) const {
    return NiPoint3(dir.x > 0 ? Max.x : Min.x, dir.y > 0 ? Max.y : Min.y,
                    dir.z > 0 ? Max.z : Min.z);
  }
};
template <class T> class SweptShape : public CombatMathUtilities::Shape {
public:
  T mShape;
  NiPoint3 Translation;
  NiPoint3 Support(const NiPoint3 &dir) const {
    NiPoint3 p = mShape.Support(dir);
    float sy = Translation.y, sx = Translation.x, sz = Translation.z;
    if (dir.x * sx + dir.y * sy + dir.z * sz > 0.0f)
      return NiPoint3(p.x + sx, p.y + sy, p.z + sz);
    return p;
  }
};
} // namespace CombatMathUtilities

class SmallAllocator48 {
public:
  union {
    unsigned capacityAndFlags;
    struct {
      unsigned capacity : 31;
      unsigned local : 1;
    };
  };
  union {
    void *heap;
    unsigned char buffer[48];
  };
  void *GetData() { return capacityAndFlags & 0x80000000u ? buffer : heap; }
  SmallAllocator48() {
    capacity = 0;
    local = 1;
  }
};

extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallAllocator48 *) throw();
extern const void *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct SimplexFunctor {
  const void *const *vtable;
  SmallAllocator48 *allocator;
};

template <class T, int N> class BSTSmallArray;

template <> class BSTSmallArray<NiPoint3, 4> : public SmallAllocator48, public BSTArrayBase {
public:
  BSTSmallArray() { BSTArrayBase_ctor(this); }
  ~BSTSmallArray() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  void Push(const NiPoint3 &p) {
    unsigned cap = capacity;
    SimplexFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = this;
    unsigned int index = BSTArrayBase_AddUninitialized(
        this, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), cap,
        12);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (static_cast<NiPoint3 *>(GetData()) + index) NiPoint3(p);
  }
  NiPoint3 &Back() { return static_cast<NiPoint3 *>(GetData())[size - 1]; }
};

extern NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {
template <class A, class B> bool CheckIntersection(const A &, const B &);

template <class A, class B> NiPoint3 CalculateSupport(const A &, const B &, const NiPoint3 &) throw();
bool UpdateSimplex(BSTSmallArray<NiPoint3, 4> &arSimplex, NiPoint3 &arDirection) throw();

template <>
// src: PC_PDB_2019 0x140958620
bool CheckIntersection<SweptShape<AABB>, SweptShape<Point> >(const SweptShape<AABB> &arShape1,
                                                             const SweptShape<Point> &arShape2) {
  BSTSmallArray<NiPoint3, 4> simplex;
  simplex.Push(CalculateSupport(arShape1, arShape2, NiPoint3_UNIT_X));
  NiPoint3 dir = -simplex.Back();
  char result = -1;
  unsigned int i = 0;
  do {
    if (i >= 20)
      break;
    NiPoint3 sup1 = arShape1.Support(dir);
    NiPoint3 sup2 = arShape2.Support(-dir);
    simplex.Push(sup1 - sup2);
    if (!(Dot(simplex.Back(), dir) >= 0.0f))
      result = 0;
    else if (UpdateSimplex(simplex, dir))
      result = 1;
    ++i;
  } while (result == -1);
  return result == 1;
}
} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_150
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
