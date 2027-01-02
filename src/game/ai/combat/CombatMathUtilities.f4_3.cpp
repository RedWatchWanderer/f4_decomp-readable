// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYMEMBERS_SPECIAL_MEMBERS
#define BSTARRAYTEMPLATES_SPECIAL_MEMBERS
#define BSTSMALLARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include "combat/CombatMathUtilities.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"

// @f4 0x14095a0f0  game/ai/combat/CombatMathUtilities.cpp:1848
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_6 {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 (allocator class names), reasoned from inline storage use
class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate() throw(); // src: PC_PDB_2019 0x141b11be0

protected:
    enum StorageMode : unsigned { HeapStorage, InlineStorage };

    struct AllocationDetails {
        unsigned capacity : 31;
        StorageMode storageMode : 1;
    };

    BSTSmallArrayHeapAllocatorCore() { allocation.capacity = 0; }

    AllocationDetails allocation;
};

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
protected:
    BSTSmallArrayHeapAllocator()
    {
        allocation.storageMode = InlineStorage;
    }

    void* QBuffer()
    {
        return allocation.storageMode == InlineStorage ? inlineBuffer : heapBuffer;
    }

private:
    union {
        unsigned char inlineBuffer[InlineBytes];
        void* heapBuffer;
    };
};

// src: PC_PDB_2019 (class names), reasoned from simplex operations
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    T* AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned index = BSTArrayBase::AddUninitialized(functor, this->allocation.capacity, sizeof(T));
        return static_cast<T*>(this->QBuffer()) + index;
    }

public:
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }

    void Push(T&& item)
    {
        new (AddUninitialized()) T(static_cast<T&&>(item));
    }

    T& Back()
    {
        return static_cast<T*>(this->QBuffer())[size - 1];
    }
};

template <class T, unsigned InlineCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * InlineCount> > {};

extern const NiPoint3 NiPoint3_UNIT_X;

namespace CombatMathUtilities {

// src: PC_PDB_2019 (shape names and layout), reasoned names for the bounds
template <class Shape>
class ShapeT {
    unsigned shapeType;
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

template <class Shape>
class SweptShape : public ShapeT<SweptShape<Shape> > {
public:
    Shape mShape;
    NiPoint3 Translation;
};

// src: PC_PDB_2019 0x1409382c0
template <class Shape>
NiPoint3 CalculateSupport(const SweptShape<Shape>& shape, const NiPoint3& direction) throw();

// src: PC_PDB_2019 0x1408cc180
bool UpdateSimplex(BSTSmallArray<NiPoint3, 4>& simplex, NiPoint3& dir) throw();

// src: reasoned name for support relative to the point
inline NiPoint3 SubtractPoint(const NiPoint3& support, const Point& point)
{
    NiPoint3 result;
    result.x = support.x - point.m_Point.x;
    result.y = support.y - point.m_Point.y;
    result.z = support.z - point.m_Point.z;
    return result;
}

// src: reasoned names for vector negation, dot product and swept box support
inline NiPoint3 Opposite(const NiPoint3& point)
{
    // Q14: Negate components in the order used by the support calculation.
    NiPoint3 opposite;
    opposite.z = -point.z;
    opposite.y = -point.y;
    opposite.x = -point.x;
    return opposite;
}

inline float Dot(const NiPoint3& left, const NiPoint3& right)
{
    return left.x * right.x + left.y * right.y + left.z * right.z;
}

inline NiPoint3 SweptBoxSupport(const SweptShape<AABB>& shape, const NiPoint3& dir)
{
    NiPoint3 support;
    support.z = dir.z > 0.0f ? shape.mShape.Max.z : shape.mShape.Min.z;
    support.y = dir.y > 0.0f ? shape.mShape.Max.y : shape.mShape.Min.y;
    support.x = dir.x > 0.0f ? shape.mShape.Max.x : shape.mShape.Min.x;

    // Q14: Keep the component evaluation order of the swept support calculation.
    NiPoint3 translation;
    translation.y = shape.Translation.y;
    translation.x = shape.Translation.x;
    translation.z = shape.Translation.z;
    const float projection = dir.y * translation.y + dir.x * translation.x + dir.z * translation.z;
    if (projection > 0.0f) {
        support.x += translation.x;
        support.y += translation.y;
        support.z += translation.z;
    }
    return support;
}

template <class Shape1, class Shape2>
bool CheckIntersection(const Shape1& arShape1, const Shape2& arShape2);

template <>
// src: PC_PDB_2019 0x14095a0f0
bool CheckIntersection<SweptShape<AABB>, Point>(const SweptShape<AABB>& arShape1,
                                              const Point& arShape2)
{
    NiPoint3 dir;
    BSTSmallArray<NiPoint3, 4> simplex;
    NiPoint3 support;
    {
        // Q14: Finish using the initial support before appending it to the simplex.
        const NiPoint3 initial = CalculateSupport(arShape1, NiPoint3_UNIT_X);
        support = SubtractPoint(initial, arShape2);
    }
    simplex.Push(static_cast<NiPoint3&&>(support));
    dir = Opposite(simplex.Back());

    // src: reasoned names for the simplex search states
    enum Result : unsigned char { Separated, Intersecting, Searching = 0xff };
    Result result = Searching;
    unsigned uiiterations = 0;
    do {
        if (uiiterations >= 20)
            break;

        simplex.Push(SubtractPoint(SweptBoxSupport(arShape1, dir), arShape2));
        if (!(Dot(simplex.Back(), dir) >= 0.0f))
            result = Separated;
        else if (UpdateSimplex(simplex, dir))
            result = Intersecting;

        ++uiiterations;
    } while (result == Searching);
    return result == Intersecting;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersection_SweptShape_AABB_Point_6
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1409b33d0  bscore/BSTArray.inl:1076
template BSTArrayIterator<CombatMathUtilities::GenericShape> BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::RemoveAt(BSTArrayIterator<CombatMathUtilities::GenericShape>);
