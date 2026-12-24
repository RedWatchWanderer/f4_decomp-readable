// Functions of Havok/geometry/internal/datastructures/dynamictree/hkcdDynamicAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f38400
namespace ns_hkcdAabbTree_queryAabbHits_hkcdDynamicTree_DefaultTree48Storage {
// hkcdTreeQueriesStacks::Dynamic<64, unsigned int>  // src: PDB 1.10.155
// A scratch array that keeps its first buffer on the thread's lifo stack.
template <int SIZE, typename T>
class TreeQueryStack : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline TreeQueryStack() : m_initialCapacity(SIZE)
	{
		T* memory = static_cast<T*>(hkAllocateStack<T>(SIZE));
		m_data = memory;
		m_localMemory = memory;
		m_capacityAndFlags = SIZE | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
	}

	__forceinline ~TreeQueryStack()
	{
		if (m_localMemory == begin())
		{
			clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	T* m_localMemory;
	int m_initialCapacity;
};

// WrappedAabbHitsQuery: appends the key of every leaf that overlaps the box.  // src: PDB 1.10.155
class WrappedAabbHitsQuery
{
public:
	WrappedAabbHitsQuery(hkArray<unsigned int, hkContainerTempAllocator>& hits, hkResult& resultOut)
		: m_hits(&hits), m_resultOut(&resultOut)
	{
	}

	hkArray<unsigned int, hkContainerTempAllocator>* m_hits;
	hkResult* m_resultOut;
};

// AabbOverlapsNoEarlyExitWrapper: the box and the callback the query walks with.  // src: PDB 1.10.155
class AabbOverlapsNoEarlyExitWrapper
{
public:
	AabbOverlapsNoEarlyExitWrapper(WrappedAabbHitsQuery& queryContext, const hkAabb& aabb)
		: m_query(&queryContext), m_aabb(aabb)
	{
	}

	WrappedAabbHitsQuery* m_query;
	hkAabb m_aabb;
};

namespace hkcdDynamicTree
{
	class DefaultTree48Storage;
}

extern "C" void hkcdTreeQueries_unary_hkcdDynamicAabbTree(const void* treePtr, TreeQueryStack<64, unsigned int>& stackInstance,
                              AabbOverlapsNoEarlyExitWrapper& query);

// hkcdAabbTree_queryAabbHits<hkcdDynamicTree::DefaultTree48Storage>  // src: PC_PDB_2019 0x141f38400
// Collects the keys of all leaves of the dynamic tree that overlap the box.
template <class TREE>
hkResult hkcdAabbTree_queryAabbHits(const void* treePtr, const hkAabb& aabb,
                                   hkArray<unsigned int, hkContainerTempAllocator>& hits)
{
	hkResult result = HK_SUCCESS;
	WrappedAabbHitsQuery wahq(hits, result);
	AabbOverlapsNoEarlyExitWrapper query(wahq, aabb);
	TreeQueryStack<64, unsigned int> stackInstance;
	hkcdTreeQueries_unary_hkcdDynamicAabbTree(treePtr, stackInstance, query);
	return result;
}

template hkResult hkcdAabbTree_queryAabbHits<hkcdDynamicTree::DefaultTree48Storage>(
	const void* treePtr, const hkAabb& aabb, hkArray<unsigned int, hkContainerTempAllocator>& hits);
}   // namespace ns_hkcdAabbTree_queryAabbHits_hkcdDynamicTree_DefaultTree48Storage

// @f4 0x141f38e80
namespace ns_hkcdTreeQueries_rayCast_hkcdDynamicAabbTree {
namespace hkcdDynamicTree
{
class DefaultTree48Storage;
}

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

template <class Storage>
struct WrappedRaycastQuery;

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_localCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_localCapacity);
    }

private:
    T* m_localMemory;
    int m_localCapacity;
};

struct hkcdTreeQueriesStacks
{
    template <int Capacity, class T>
    struct Dynamic : hkLocalArray<T>
    {
        __forceinline Dynamic() : hkLocalArray<T>(Capacity) {}
        __forceinline ~Dynamic() {}
    };
};

template <template <int, class> class Stacks, int Capacity, int Options>
class hkcdTreeQueries
{
public:
    template <class Query>
    struct RayCastWrapper
    {
        Query& m_query;
        hkcdRay m_ray;
        hkUint32 m_hitNode;

        __forceinline RayCastWrapper(Query& query, const hkcdRay& ray) : m_query(query), m_ray(ray), m_hitNode(-1) {}
    };

    template <class Tree, class Stack, class Query>
    static void unary(const Tree& tree, Stack& stack, Query& query);

    template <class Tree, class Query>
    static hkSimdFloat32 rayCast(const Tree& tree, const hkcdRay& ray, Query& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
typedef hkcdDynamicTree::DefaultTree48Storage TreeStorage;
typedef WrappedRaycastQuery<TreeStorage> RaycastQuery;

// src: PC_PDB_2019 0x141f38e80
template <>
template <>
hkSimdFloat32 TreeQueries::rayCast(const TreeStorage& tree, const hkcdRay& ray, RaycastQuery& query)
{
    RayCastWrapper<RaycastQuery> wrapper(query, ray);
    {
        hkcdTreeQueriesStacks::Dynamic<64, hkUint32> stack;
        unary(tree, stack, wrapper);
    }
    return wrapper.m_ray.m_direction.getComponent<3>();
}
}   // namespace ns_hkcdTreeQueries_rayCast_hkcdDynamicAabbTree

// @f4 0x141f390e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_sphereCast_hkcdDynamicAabbTree {
// src: PC_PDB_2019 0x141f390e0
// hkcdTreeQueries<Dynamic,64,0>::sphereCast<DefaultTree48Storage, WrappedRaycastQuery<DefaultTree48Storage>>: wrap the
// query in a SphereCastWrapper (masterQuery), run the stack-based unary walk with a 64-entry local stack and return
// the hit fraction left in the ray direction's w.
// Havok 2014.1 unit (hkcdDynamicAabbTree.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    __forceinline const hkSimdReal getFraction() const { return m_direction.getComponent<3>(); }

    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in for hkLocalArray: an hkArray whose initial storage comes from the LIFO stack allocator.
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = hkAllocateStack<T>(capacity, "hkLocalArray");
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkcdDynamicTree
{
public:
    struct DynamicStorage32
    {
        typedef hkUint32 Index;
        hkUint8 m_pad0[0x28];
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
    };

    class DefaultTree48Storage : public Tree<DynamicStorage32>
    {
    };
};

namespace hkcdAabbTreeQueries
{
    class RaycastCollector;
}

template <typename TREE>
struct WrappedRaycastQuery
{
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    hkUint32 m_hasHit;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic : public hkLocalArray<T>
    {
        __forceinline Dynamic() : hkLocalArray<T>(N) {}
        __forceinline ~Dynamic() {}
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        __forceinline BaseWrapper(QUERY* query) : m_query(query) {}

        QUERY* m_query;
    };

    template <typename QUERY>
    struct SphereCastWrapper : public BaseWrapper<QUERY>
    {
        __forceinline SphereCastWrapper(QUERY* query, const hkcdRay& ray, hkSimdRealParameter radius)
            : BaseWrapper<QUERY>(query), m_ray(ray), m_selectResult(-1)
        {
            m_radius.setAll(radius);
        }

        __forceinline const hkSimdReal getFraction() const { return m_ray.getFraction(); }

        hkcdRay m_ray;
        hkVector4 m_radius;
        int m_selectResult;
    };

    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename TREE, typename QUERY>
    static __forceinline void unary(const TREE& tree, QUERY& query)
    {
        STACK<STACK_SIZE, typename TREE::Index> stack;
        unary(tree, stack, query);
    }

    template <typename TREE, typename QUERY>
    static hkSimdReal sphereCast(const TREE& tree, const hkcdRay& ray, hkSimdRealParameter radius, QUERY& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

template <>
template <>
hkSimdReal hkcdDynamicQueries64::sphereCast<hkcdDynamicTree::DefaultTree48Storage, WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >(
    const hkcdDynamicTree::DefaultTree48Storage& tree, const hkcdRay& ray, hkSimdRealParameter radius,
    WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>& query)
{
    SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > masterQuery(&query, ray, radius);
    unary(tree, masterQuery);
    return masterQuery.getFraction();
}
}   // namespace ns_hkcdTreeQueries_sphereCast_hkcdDynamicAabbTree
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
