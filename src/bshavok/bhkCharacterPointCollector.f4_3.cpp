// Functions of bshavok/bhkCharacterPointCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "Setting.h"

// @f4 0x141e1c030
namespace ns_BSTArray_ConditionalRemove_lambda_9bc85139_bool {
// src: PC_PDB_2019 0x141e1c030
struct hknpCollisionResult {
    struct BodyInfo {
        unsigned int m_bodyId;
        unsigned short m_shapeMaterialId;
        unsigned int m_shapeKey;
        unsigned int m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };

    __m128 m_position;
    __m128 m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

class bhkCharacterPointCollector {
public:
    enum bhkCollisionObjectState {
        COLLISION_OBJECT_NEW, COLLISION_OBJECT_REMOVED, COLLISION_OBJECT_UNTOUCHED
    };

    struct CollisionData {
        bhkCollisionObjectState eColState;
        hknpCollisionResult Point;
        NiRefObject* spColObj;

        ~CollisionData() {
            if (spColObj)
                spColObj->DecRefCount();
        }
    };
};

typedef bhkCharacterPointCollector::CollisionData CollisionData;
static_assert(sizeof(CollisionData) == 128, "collision record size");

class BSTAlignedHeapArrayAllocatorBase {
public:
    void* pBuffer;
    unsigned int iAllocSize;
};

template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};

template<int Alignment>
class BSTAlignedHeapArrayAllocator<Alignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase {};

template<class T> class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* item) : pCurrent(item) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& other) const {
        return pCurrent != other.pCurrent;
    }
protected:
    const T* pCurrent;
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    BSTArrayIterator(T* item) : BSTArrayConstIterator<T>(item) {}
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue, SkipChildren };
}

struct CollisionRemovalPredicate {
    BSContainer::ForEachResult operator()(CollisionData& item, bool& removed) const {
        removed = item.eColState == bhkCharacterPointCollector::COLLISION_OBJECT_REMOVED;
        if (!removed)
            item.eColState = bhkCharacterPointCollector::COLLISION_OBJECT_REMOVED;
        return BSContainer::Continue;
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;
    T* buffer() { return static_cast<T*>(pBuffer); }
    Iterator begin() { if (!size) return Iterator(0);
        return Iterator(buffer()); }
    Iterator end() { return Iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned int index, unsigned int count);

    Iterator RemoveAt(Iterator where) {
        unsigned int index = static_cast<unsigned int>(&*where - buffer());
        Remove(index, 1);
        if (!size) return Iterator(0);
        return Iterator(buffer() + index);
    }

    Iterator RemoveFast(Iterator where) {
        unsigned int index = static_cast<unsigned int>(&*where - buffer());
        unsigned int tail = size - index - 1;
        unsigned int moveCount = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(buffer(), index, size - moveCount, moveCount, sizeof(T));
        --size;
        if (!size) return Iterator(0);
        return Iterator(buffer() + index);
    }

    template<class Predicate>
    void ConditionalRemove(const Predicate& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x141e1c030
template<> template<>
void BSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConditionalRemove(
    const CollisionRemovalPredicate& aFunctor, bool abRemoveFast)
{
    Iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_9bc85139_bool
