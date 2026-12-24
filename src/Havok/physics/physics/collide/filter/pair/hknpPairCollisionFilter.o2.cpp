// Functions of Havok/physics/physics/collide/filter/pair/hknpPairCollisionFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <type_traits>

// @f4 0x1418ebb10
namespace ns_hkMath_max2_int_int_hknpPairCollisionFilter {
int hkMath_max2_int_int_hknpPairCollisionFilter(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_max2_int_int_hknpPairCollisionFilter

// @f4 0x1418ebb20
namespace ns_hknpPairCollisionFilter_ctor_hknpCollisionFilter {
// src: PC_PDB_2019 0x1418ebb20

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    union
    {
        struct
        {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        unsigned int m_sizeAndCount;
    };

    inline hkReferencedObject() throw()
        : m_sizeAndCount(0xffff0001)
    {
    }

    virtual ~hkReferencedObject() {}

    inline void addReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_sizeAndCount, newVal, oldVal) != oldVal);
        }
    }
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_PAIR = 3
    };

    unsigned char m_type;
    char m_pad[7];

    inline hknpCollisionFilter(Type type) throw()
        : m_type((unsigned char)type)
    {
    }

    virtual ~hknpCollisionFilter() {}
};

template <typename Key, typename Value, typename Ops = void, typename Alloc = void>
class hkMap
{
public:
    void* m_table;
    int m_numElems;
    int m_hashMod;

    inline hkMap() throw()
        : m_table(0), m_numElems(0), m_hashMod(-1)
    {
    }
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;

    inline hkRefPtr(T* p) throw()
    {
        if (p)
        {
            p->addReference();
        }
        m_pntr = p;
    }
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    struct Key {};
    struct MapOperations {};

    hkMap<Key, unsigned int, MapOperations> m_disabledPairs;
    hkRefPtr<const hknpCollisionFilter> m_childFilter;

    hknpPairCollisionFilter(const hknpCollisionFilter* childFilter);
    virtual ~hknpPairCollisionFilter();
};

// src: PC_PDB_2019 0x1418ebb20
hknpPairCollisionFilter::hknpPairCollisionFilter(const hknpCollisionFilter* childFilter)
    : hknpCollisionFilter(TYPE_PAIR),
      m_disabledPairs(),
      m_childFilter(childFilter)
{
}
}   // namespace ns_hknpPairCollisionFilter_ctor_hknpCollisionFilter

// @f4 0x1418ebb90
namespace ns_hknpPairCollisionFilter_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x1418ebb90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();

    uint8_t pad08[0x10];
};

struct hkMap_hknpPairCollisionFilter_Key_unsigned_int_h_335d
{
    hkMap_hknpPairCollisionFilter_Key_unsigned_int_h_335d() : unk00(0), unk08(0), unk0C((uint32_t)0xffffffff) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    hknpPairCollisionFilter(hkFinishLoadedObjectFlag);

    hkMap_hknpPairCollisionFilter_Key_unsigned_int_h_335d m_disabledPairs;   // 18 hkMap<hknpPairCollisionFilter::Key,unsigned int,hknpPairCollisionFilter::MapOperations,hkContainerHeapAllocator>
    uint8_t m_childFilter[0x8];   // 28 hkRefPtr<hknpCollisionFilter const >
};

hknpPairCollisionFilter::hknpPairCollisionFilter(hkFinishLoadedObjectFlag flag)
    : m_disabledPairs()
{
}
}   // namespace ns_hknpPairCollisionFilter_ctor_hkFinishLoadedObjectFlag

// @f4 0x1418ebbc0
namespace ns_hknpPairCollisionFilter_disableCollisionsBetween {
// src: PC_PDB_2019 0x1418ebbc0

// Body ids are handles around a 32-bit value.
struct hknpBodyId
{
    unsigned int m_value;               // +0x00
};

// The heap allocator interface; only the address of the global instance is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A growable array whose subscript takes a signed index (Havok's hkArray).
template <typename T>
class hkArray
{
public:
    T& operator[](int index) { return m_data[index]; }

    T* m_data;                          // +0x00
    int m_size;                         // +0x08
    int m_capacityAndFlags;             // +0x0c
};

// The pair filter's base: a reference-counted object.
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();

    unsigned short m_refCount;          // +0x08
    unsigned short m_memSize;           // +0x0a
    unsigned int m_filterFlags;         // +0x0c
    unsigned __int64 m_userData;        // +0x10
};

// A body as stored in the world's body array; only the fields this function reads are named.
class hknpBody
{
public:
    hknpBodyId m_id;                    // +0x00
    unsigned int m_flags;               // +0x04
    unsigned char m_motionState[0x38];  // +0x08
    unsigned char m_cacheFlags;         // +0x40
    unsigned char m_shapeState[0x3b];   // +0x41
    short m_cachedPriority;             // +0x7c
    unsigned char m_trailingState[0x12];// +0x7e
};

class hknpBodyManager
{
public:
    unsigned char m_pad00[0x10];        // +0x00
    hkArray<hknpBody> m_bodies;         // +0x10
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    virtual ~hknpWorld();

    unsigned int m_referenceCount;              // +0x08
    unsigned int m_referenceFlags;              // +0x0c
    hknpBodyManager m_bodyManager;              // +0x10
    unsigned char m_otherState[0x690 - 0x30];   // +0x30
    hknpThreadSafetyCheck m_threadSafetyCheck;  // +0x690

    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
};

// The map's base: only the two lookups this function performs are declared.
template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
    VALUE getWithDefault(KEY key, VALUE defaultValue) const;
    VALUE insert(hkMemoryAllocator& allocator, KEY key, VALUE value);
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    struct Key
    {
        Key(hknpBodyId bodyA, hknpBodyId bodyB)
        {
            if (bodyA.m_value < bodyB.m_value)
            {
                m_bodyA = bodyA;
                m_bodyB = bodyB;
            }
            else
            {
                m_bodyA = bodyB;
                m_bodyB = bodyA;
            }
        }

        hknpBodyId m_bodyA;             // +0x00
        hknpBodyId m_bodyB;             // +0x04
    };

    struct MapOperations
    {
    };

    int disableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB);

    hkMapBase<Key, unsigned int, MapOperations> m_disabledPairs;   // +0x18
};

// Two body priorities compared through their bit patterns, which keep the same order.
union BodyPriority
{
    int m_bits;
    float m_value;
};

int hknpPairCollisionFilter::disableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
{
    Key key(bodyIdA, bodyIdB);

    unsigned __int64 count = m_disabledPairs.getWithDefault(key, 0);
    m_disabledPairs.insert(hkContainerHeapAllocator_s_alloc, key, (unsigned int)count + 1);

    int indexA = bodyIdA.m_value;
    world->m_threadSafetyCheck.acquireReadAccess();
    hknpBody* bodyA = &world->m_bodyManager.m_bodies[indexA];
    world->m_threadSafetyCheck.releaseReadAccess();

    int indexB = bodyIdB.m_value;
    world->m_threadSafetyCheck.acquireReadAccess();
    hknpBody* bodyB = &world->m_bodyManager.m_bodies[indexB];
    world->m_threadSafetyCheck.releaseReadAccess();

    hknpBodyId rebuiltId;
    if ((bodyA->m_cacheFlags & 2) == 0)
    {
        rebuiltId = bodyIdB;
    }
    else
    {
        rebuiltId = bodyIdA;
        if (bodyB->m_cacheFlags & 2)
        {
            BodyPriority priorityA;
            BodyPriority priorityB;
            priorityB.m_bits = bodyB->m_cachedPriority << 16;
            priorityA.m_bits = bodyA->m_cachedPriority << 16;
            if (priorityA.m_value > priorityB.m_value)
                rebuiltId = bodyIdB;
        }
    }

    world->rebuildBodyCollisionCaches(rebuiltId);
    return (int)count + 1;
}
}   // namespace ns_hknpPairCollisionFilter_disableCollisionsBetween

// @f4 0x1418ebcd0
namespace ns_hknpPairCollisionFilter_enableCollisionsBetween {
class hknpWorld;

// src: PC_PDB_2019, hknpBodyId base and invalid value
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    int getIndex() const { return static_cast<int>(m_value); }
};

// src: PC_PDB_2019, forceBodyPairCollisions parameter
struct hknpBodyIdPair
{
    hknpBodyIdPair(const hknpBodyId& bodyIdA, const hknpBodyId& bodyIdB) :
        m_bodyIdA(bodyIdA), m_bodyIdB(bodyIdB)
    {
    }

    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;
};

// src: reasoned names for the body transform and allocation flags
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    };

    hkTransform m_transform;
    hkFlags<FlagsEnum, hkUint32> m_flags;
    std::aligned_storage<76, 4>::type m_collisionData;
};

class hknpBodyManager
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        const int index = bodyId.getIndex();
        return bodyId.isValid() &&
               static_cast<hkUint32>(index) < static_cast<hkUint32>(m_bodies.getCapacity()) &&
               m_bodies[index].m_flags.anyIsSet(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC);
    }

private:
    // src: reasoned names for body storage and bookkeeping
    std::aligned_storage<16, 8>::type m_storageAllocator;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<168, 8>::type m_bodyBookkeeping;
};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: reasoned name for a scoped read-access guard
    class ReadAccess
    {
    public:
        explicit __forceinline ReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        __forceinline ~ReadAccess()
        {
            m_check.releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    std::aligned_storage<64, 8>::type m_state;
};

class hkBlockStreamAllocator;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpActionManager;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpConstraintAtomSolver;
class hknpContactConstraintSolver;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSpaceSplitter;

class hknpSolverVelocity;
class hknpSolverSumVelocity;

// src: PC_PDB_2019, hknpWorld member layout
class hknpWorld : public hkReferencedObject
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    void forceBodyPairCollisions(hknpBodyIdPair* pairs, int numPairs);

private:
    hknpBodyManager m_bodyManager;
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    std::aligned_storage<96, 16>::type m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    std::aligned_storage<256, 8>::type m_lastFrameContactData;
    std::aligned_storage<4, 4>::type m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    std::aligned_storage<320, 16>::type m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    std::aligned_storage<232, 8>::type m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned __int64 m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    std::aligned_storage<24, 8>::type m_dirtyMaterials;
    std::aligned_storage<24, 8>::type m_dirtyQualities;
    std::aligned_storage<40, 8>::type m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    std::aligned_storage<4, 4>::type m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    std::aligned_storage<1, 1>::type m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    std::aligned_storage<1, 1>::type m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

};

// src: PC_PDB_2019, hknpPairCollisionFilter base
class hknpCollisionFilter : public hkReferencedObject
{
protected:
    // src: reasoned name for the enabled collision query mask
    hkUint32 m_enabledQueries;
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    int enableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB);

private:
    // src: PC_PDB_2019, disabled-pair map key and operations
    struct Key
    {
        hknpBodyId m_bodyIdA;
        hknpBodyId m_bodyIdB;

        Key(const hknpBodyId& bodyIdA, const hknpBodyId& bodyIdB)
        {
            if (bodyIdA < bodyIdB)
            {
                m_bodyIdA = bodyIdA;
                m_bodyIdB = bodyIdB;
            }
            else
            {
                m_bodyIdA = bodyIdB;
                m_bodyIdB = bodyIdA;
            }
        }
    };

    struct MapOperations;

    hkMap<Key, hkUint32, MapOperations> m_disabledPairs;
    hkRefPtr<const hknpCollisionFilter> m_childFilter;
};

// src: PC_PDB_2019 0x1418ebcd0
int hknpPairCollisionFilter::enableCollisionsBetween(hknpWorld* world, hknpBodyId bodyIdA, hknpBodyId bodyIdB)
{
    Key key(bodyIdA, bodyIdB);
    hkUint32 count = m_disabledPairs.getWithDefault(key, 0);
    if (count == 0)
    {
        return 0;
    }

    --count;
    if (count != 0)
    {
        m_disabledPairs.insert(key, count);
    }
    else
    {
        m_disabledPairs.remove(key);
        if (world->isBodyValid(bodyIdA) && world->isBodyValid(bodyIdB))
        {
            hknpBodyIdPair bodyPair(bodyIdA, bodyIdB);
            world->forceBodyPairCollisions(&bodyPair, 1);
        }
    }
    return static_cast<int>(count);
}
}   // namespace ns_hknpPairCollisionFilter_enableCollisionsBetween

// @f4 0x1418ebe40
namespace ns_hknpPairCollisionFilter_clearAll {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkMapBase_clear_hknpPairCollisionFilter(void*);

void hknpPairCollisionFilter_clearAll(Object* apArg1)
{
    hkMapBase_clear_hknpPairCollisionFilter(&apArg1->m18);
}
}   // namespace ns_hknpPairCollisionFilter_clearAll

// @f4 0x1418ebf00
namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_u_char {
namespace hknpCollisionQueryType
{
	enum Enum
	{
		kDefault = 0
	};
}

class hknpCollisionFilter
{
public:
	virtual void VirtualSlot0();
	virtual void VirtualSlot1();
	virtual void VirtualSlot2();
	virtual void VirtualSlot3();
	virtual void VirtualSlot4();
	virtual void VirtualSlot5();
	virtual void VirtualSlot6();
	virtual void VirtualSlot7();
	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
	uint64_t unk008;
	uint64_t unk010;
	uint64_t m_disabledPairs[2];
	const hknpCollisionFilter* m_childFilter;	// 0x28

	virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
};

// src: PC_PDB_2019 0x1418ebf00
bool hknpPairCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const
{
	if (m_childFilter && !m_childFilter->isCollisionEnabled(queryType, layerIndex))
		return false;
	return true;
}
}   // namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_u_char

// @f4 0x1418ebf30
namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpBodyId_hknpBodyId {
struct hknpBodyId { uint32_t m_serialAndIndex; };
struct hknpCollisionQueryType { enum Enum { QUERY_DEFAULT }; };

class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;
    char base[16];
};

class Dummy;

template <class K, class V, class Ops>
struct hkMapBase
{
    Dummy* findKey(K key) const;
    int getIndex(Dummy* it) const { return (int)(long long)it; }
    bool isValid(Dummy* it) const { return getIndex(it) <= m_hashMod; }
    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hknpPairCollisionFilter : public hknpCollisionFilter
{
public:
    struct Key { uint32_t m_a; uint32_t m_b; };
    struct MapOperations {};
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const;
    hkMapBase<Key, unsigned int, MapOperations> m_disabledPairs;  // 0x18
    hknpCollisionFilter* m_childFilter;                                                   // 0x28
};

// src: PC_PDB_2019 0x1418ebf30
bool hknpPairCollisionFilter::isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId bodyIdA, hknpBodyId bodyIdB) const
{
    if (m_childFilter && !m_childFilter->isCollisionEnabled(queryType, bodyIdA, bodyIdB))
        return false;
    Key key;
    if (bodyIdA.m_serialAndIndex < bodyIdB.m_serialAndIndex) { key.m_a = bodyIdA.m_serialAndIndex; key.m_b = bodyIdB.m_serialAndIndex; }
    else { key.m_a = bodyIdB.m_serialAndIndex; key.m_b = bodyIdA.m_serialAndIndex; }
    return !m_disabledPairs.isValid(m_disabledPairs.findKey(key));
}
}   // namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpBodyId_hknpBodyId

// @f4 0x1418ebfa0
namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpQueryFilterData_hknpBody {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hknpCollisionQueryType
{
    enum Enum
    {
    };
};

struct hknpQueryFilterData
{
};

struct hknpBody
{
};

struct hknpPairCollisionFilter
{
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct PairFilterCallback
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual bool unknown038() = 0;
};

bool hknpPairCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpQueryFilterData_hknpBody(const hknpPairCollisionFilter* object, hknpCollisionQueryType::Enum type, const hknpQueryFilterData& filterData, const hknpBody& body)
{
    PairFilterCallback* callback = (PairFilterCallback*)object->unknown028;
    if (callback != NULL)
    {
        if (!callback->unknown038())
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpQueryFilterData_hknpBody

// @f4 0x1418ebfd0
namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpPairCollisionFilter {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hknpCollisionQueryType
{
    enum Enum;
}

struct hknpCollisionFilter
{
    struct FilterInput
    {
        uint8_t unknown000[0x40];
    };

    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual bool unknown028(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpPairCollisionFilter
{
    uint8_t unknown000[0x28];
    const hknpCollisionFilter* childFilter;
};

bool hknpPairCollisionFilter_isCollisionEnabled_hknpPairCollisionFilter(const hknpPairCollisionFilter* object, hknpCollisionQueryType::Enum queryType, bool targetShapeIsB, const hknpCollisionFilter::FilterInput& shapeInputA, const hknpCollisionFilter::FilterInput& shapeInputB)
{
    const hknpCollisionFilter* child = object->childFilter;
    if (child != NULL)
    {
        if (!child->unknown028(queryType, targetShapeIsB, shapeInputA, shapeInputB))
            return false;
    }
    return true;
}
}   // namespace ns_hknpPairCollisionFilter_isCollisionEnabled_hknpPairCollisionFilter
