// Functions of bsanimation/AnimationSpeedInformation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1416ebf90
namespace ns_AreDirectionsCloseEnough {
// Answers whether two directions (angles in radians) are close enough: their difference, wrapped into -pi..pi, must be
// smaller than the tolerance in fMaxDirectionAngleDifferenceToConsiderForSpeedSC_AnimationSpeedInformation.
// Names from the PDB (src: PDB 1.10.155): AreDirectionsCloseEnough and the tolerance global
// fMaxDirectionAngleDifferenceToConsiderForSpeedSC (in a comment; it keeps its placeholder).

extern const float fMaxDirectionAngleDifferenceToConsiderForSpeedSC_AnimationSpeedInformation;   // fMaxDirectionAngleDifferenceToConsiderForSpeedSC (src: PDB 1.10.155)

namespace {
bool AreDirectionsCloseEnough(const float direction1, const float direction2)
{
    const float minimum = -3.14159265f;
    const float maximum = 3.14159265f;
    float difference = direction1 - direction2;
    if (difference > maximum)
        difference = fmodf(difference - minimum, maximum - minimum) + minimum;
    else if (difference < minimum)
        difference = fmodf(difference - minimum, maximum - minimum) + maximum;
    return fabsf(difference) < fMaxDirectionAngleDifferenceToConsiderForSpeedSC_AnimationSpeedInformation;
}

}
}   // namespace ns_AreDirectionsCloseEnough

// @f4 0x1416ec020
namespace ns_AreDirectionsAligned {
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformation;

bool AreDirectionsAligned_float_float(float angle, float reference)
{
    const float pi = 3.14159274f;
    const float lowerLimit = -pi;
    const float fullTurn = 6.28318548f;
    float difference = angle - reference;
    if (difference > pi)
    {
        difference = fmodf(difference - lowerLimit, fullTurn) - pi;
    }
    else if (difference < lowerLimit)
    {
        difference = fmodf(difference - lowerLimit, fullTurn) + pi;
    }
    return fabsf(difference) < fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformation;
}
}   // namespace ns_AreDirectionsAligned

// @f4 0x1416ec720
namespace ns_ArrayPartitionRecursive_AnimationSpeedInformation {
class ScrapHeap;
namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float speed;
};
}

template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};

namespace TupleUtils {
    template <class K, class V>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<K, V>& value, const BSTTuple<K, V>& pivot) const {
            return value.first > pivot.first;
        }
    };
}

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed > SpeedEntry;
typedef TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed > SpeedOrder;
static_assert(sizeof(SpeedEntry) == sizeof(uint64_t), "Speed entry swap size");

template <>
// src: PC_PDB_2019 0x1416ec720
unsigned ArrayPartitionRecursive(BSTArray<SpeedEntry, BSScrapArrayAllocator>& arArray,
                                 const SpeedOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const SpeedEntry& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last) {
            SpeedEntry& lower = arArray[left];
            SpeedEntry& upper = arArray[last];
            uint64_t temp;
            memcpy(&temp, &lower, sizeof(lower));
            memcpy(&lower, &upper, sizeof(lower));
            memcpy(&upper, &temp, sizeof(upper));
        }
    }
    SpeedEntry& first = arArray[aiLowIndex];
    SpeedEntry& end = arArray[last];
    uint64_t temp;
    memcpy(&temp, &first, sizeof(first));
    memcpy(&first, &end, sizeof(first));
    memcpy(&end, &temp, sizeof(end));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_AnimationSpeedInformation
