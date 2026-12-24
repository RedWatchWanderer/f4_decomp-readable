// Functions of bshavok/bhkCharacterPointCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"

// @f4 0x141e1af90
namespace ns_bhkCharacterPointCollector_dtor {
extern const hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;
extern __declspec(thread) unsigned int etMemContextS_2;
class MemoryContextScope {
    unsigned previous;
public:
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }
};
struct hknpCollisionResult {
    struct BodyInfo {
        unsigned bodyID;
        unsigned short materialID;
        unsigned shapeKey, filterInfo;
        unsigned __int64 userData;
    };
    hkVector4f position, normal;
    float fraction;
    BodyInfo queryBody, hitBody;
    unsigned queryType, hitResult;
};
class hknpCollisionQueryCollector : public hkBaseObject {
protected:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
public:
    virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
public:
    virtual ~hknpAllHitsCollector() { reset(); }
    virtual void reset() {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
        m_hits.clear();
    }
};
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount() {
        unsigned count = _InterlockedDecrement(&m_uiRefCount);
        if (!count) DeleteThis();
    }
};
template<class T> struct NiPointer {
    T* ptr;
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
};
class BSTAlignedHeapArrayAllocatorBase {
public:
    void* data;
    unsigned int capacity;
};
extern void BSTAlignedHeapArrayAllocatorBase_Deallocate(BSTAlignedHeapArrayAllocatorBase* self);
template<int Alignment> struct BSTAlignedHeapArrayAllocator { class Allocator; };
template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator : public BSTAlignedHeapArrayAllocatorBase {};
template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
};
class bhkWorld;
class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
    struct CollisionData {
        hknpCollisionResult hit;
        hkVector4f contact;
        NiPointer<NiRefObject> object;
        char result[8];
    };
    unsigned CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    BSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator> CollisionA;
    virtual ~bhkCharacterPointCollector();
};

// src: PC_PDB_2019 0x141e1af90
bhkCharacterPointCollector::~bhkCharacterPointCollector()
{
    MemoryContextScope context(0x39);
    auto& collisions = CollisionA;
    CollisionData* items = static_cast<CollisionData*>(collisions.data);
    if (items) {
        const unsigned count = collisions.size;
        if (count) {
            const size_t elementCount = count;
            for (size_t i = 0; i < elementCount; ++i)
                items[i].~CollisionData();
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(&collisions);
        collisions.size = 0;
    }
}
}   // namespace ns_bhkCharacterPointCollector_dtor

// @f4 0x141e1b920
namespace ns_bhkCharacterPointCollector_handleCollisions {
extern __declspec(thread) int etMemContextS_2;

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class AutoMemContext {
public:
    AutoMemContext(int eContext) {
        eOldContext = etMemContextS_2;
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() {
        etMemContextS_2 = eOldContext;
    }

private:
    int eOldContext;
};

class CFilter {
public:
    CFilter() : uiFilter(0) {}
    uint32_t uiFilter;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : pCurrent(0) {}
    BSTArrayIterator(T* p) : pCurrent(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& rhs) const { return pCurrent != rhs.pCurrent; }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
    T& operator*() const { return *pCurrent; }

    T* pCurrent;
};

extern void BSTArray_Remove_bhkCharacterPointCollector(void* pArray, uint32_t uiIndex, uint32_t uiCount);

template <class T, class Alloc>
class CollisionBSTArray : public Alloc, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(pBuffer));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(pBuffer) + size);
    }

    iterator RemoveAt(iterator it) {
        uint32_t uiIndex = static_cast<uint32_t>(it.pCurrent - static_cast<T*>(pBuffer));
        BSTArray_Remove_bhkCharacterPointCollector(this, uiIndex, 1);
        if (size == 0) {
            return iterator();
        }
        return iterator(static_cast<T*>(pBuffer) + uiIndex);
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(Func& func) {
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++it) {
            if (func(*it) == BSContainer::kAbort) {
                return BSContainer::kAbort;
            }
        }
        return BSContainer::kContinue;
    }

    template <class Pred>
    void ConditionalRemove(const Pred& pred) {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(); it != end() && eResult == BSContainer::kContinue; ) {
            bool bRemove = false;
            eResult = pred(*it, bRemove);
            if (bRemove) {
                it = RemoveAt(it);
            } else {
                ++it;
            }
        }
    }
};

struct hknpCollisionResult {
    struct BodyInfo {
        uint32_t m_bodyId;
        uint32_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<size_t> m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    hkPadSpu<uint32_t> m_hitResult;
};

class bhkTrapListener {
public:
    virtual ~bhkTrapListener();
    virtual bool contactPointAddedCallback(const hknpCollisionResult& result) = 0;
    virtual bool contactPointRemovedCallback(const hknpCollisionResult& result) = 0;
};

class bhkWorld {
public:
    uint8_t unk00[0x160];
    bhkTrapListener* pTrapListener;

    bhkTrapListener* GetTrapListener() const { return pTrapListener; }
};

class hknpBSWorld {
public:
    uint8_t unk00[0x6d0];
    bhkWorld* pBhkWorld;

    bhkWorld* GetBhkWorld() const { return pBhkWorld; }
};

class bhkNPCollisionObject {
public:
    CFilter GetCollisionFilterInfo() const;
};

extern const hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* pColObj);

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    void reset() {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hits.clear();
    }

    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

class bhkCharacterPointCollector : public hknpAllHitsCollector {
public:
    struct __declspec(align(16)) CollisionData {
        uint32_t eColState;
        uint32_t unk04[3];
        hknpCollisionResult Point;
        bhkNPCollisionObject* spColObj;
        uint64_t unk78;
    };

    struct CollisionHandlerFunc {
        BSContainer::ForEachResult operator()(CollisionData& data) {
            const hknpBSWorld* pWorld = bhkNPCollisionObject_GetWorld(data.spColObj);
            bhkWorld* pBhkWorld = pWorld ? pWorld->GetBhkWorld() : 0;
            if (pBhkWorld) {
                CFilter filter = data.spColObj->GetCollisionFilterInfo();
                uint32_t uiLayer = filter.uiFilter & 0x7f;
                bool isTrap = (uiLayer == 14 || uiLayer == 16);
                bhkTrapListener* pListener = isTrap ? pBhkWorld->GetTrapListener() : 0;
                if (pListener) {
                    if (data.eColState == 0) {
                        pListener->contactPointAddedCallback(data.Point);
                    } else if (data.eColState == 1) {
                        pListener->contactPointRemovedCallback(data.Point);
                    }
                }
            } else if (pWorld) {
                data.eColState = 1;
            }
            return BSContainer::kContinue;
        }
    };

    void handleCollisions();

private:
    uint32_t CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    CollisionBSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> CollisionA;
};

struct CollisionRemovalPredicate {
    BSContainer::ForEachResult operator()(bhkCharacterPointCollector::CollisionData& data, bool& bRemove) const {
        bRemove = (data.eColState == 1);
        if (!bRemove) {
            data.eColState = 1;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x141e1b920
void bhkCharacterPointCollector::handleCollisions() {
    AutoMemContext context(0x39);
    hknpAllHitsCollector::reset();

    CollisionHandlerFunc handler;
    CollisionA.ForEach(handler);

    CollisionRemovalPredicate predicate;
    CollisionA.ConditionalRemove(predicate);
}
}   // namespace ns_bhkCharacterPointCollector_handleCollisions
