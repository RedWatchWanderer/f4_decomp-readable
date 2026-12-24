// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1418f6eb0
namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    void* m10; // +0x10
};


Object* hknpConstraintAtomSolverSetup_ConstraintStates_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_ctor

// @f4 0x1418f6ed0
namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_clearAndDeallocate {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintState
    {
        hkUint16 m_islandId;
        hkUint16 m_sortKey;
        hkUint32 m_constraintIndex;
    };

    struct ConstraintStates
    {
    public:
        void clearAndDeallocate();

    private:
        hkArray<ConstraintState, hkContainerHeapAllocator> m_states;
        int m_numActiveConstraints;
        int m_numInactiveConstraints;
    };
};

// src: PC_PDB_2019 0x1418f6ed0
void hknpConstraintAtomSolverSetup::ConstraintStates::clearAndDeallocate()
{
    m_states._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    m_numActiveConstraints = 0;
    m_numInactiveConstraints = 0;
}
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_clearAndDeallocate

// @f4 0x1418f72c0
namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_sortReactivated {
// Timer stream (Havok hkMonitorStream), per-thread slot hkMonitorStream_m_instance.
struct hkMonitorStreamCommand
{
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;
};

struct hkMonitorStream
{
    char* m_start;
    hkMonitorStreamCommand* m_end;
    char* m_capacityMarker;
    char* m_capacity;
};

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
extern const unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[];
extern "C" unsigned __int64 __rdtsc(void);

struct hknpIslandIdDiscriminant {};
typedef hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> hknpIslandId;

struct hknpBodyManager
{
    char pad[0x78];
    unsigned char* m_bodyFlags;   // per-body class byte, indexed by body id
};

class hknpWorld
{
public:
    char pad[16];
    hknpBodyManager m_bodyManager;
};

struct hknpConstraint
{
    int m_bodyIdA;
    int m_bodyIdB;
    char rest[48];
};

struct hknpConstraintAtomSolverSetup
{
    struct ConstraintState
    {
        unsigned short m_islandId;
        unsigned short m_sortKey;
        unsigned int m_constraintIndex;
    };
    struct SortReactivatedConstraintState {};
    struct ConstraintStates : public hkArray<ConstraintState, hkContainerHeapAllocator>
    {
        int m_numActive;
        int m_numReactivated;
        void sortReactivated(hknpWorld* world, const hknpConstraint* constraints,
                             const hkArray<hknpIslandId, hkContainerHeapAllocator>& activatedIslandIds);
    };
};

void hkAlgorithm_explicitStackQuickSort(hknpConstraintAtomSolverSetup::ConstraintState* data, int count, int cmp);

static inline void beginTimer(const char* name)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    hkMonitorStreamCommand* cmd = stream->m_end;
    if (cmd < (hkMonitorStreamCommand*)stream->m_capacity)
    {
        cmd->m_commandAndMonitor = name;
        cmd->m_time0 = (unsigned int)__rdtsc();
        stream->m_end = cmd + 1;
    }
}

static inline unsigned char sortKeyFor(size_t classB, size_t classA)
{
    return hknpSpaceSplitter_s_cellPairToLinkIdlookup[classB * 0x11 + classA];
}

// src: PC_PDB_2019 0x1418f72c0
void hknpConstraintAtomSolverSetup::ConstraintStates::sortReactivated(
    hknpWorld* world, const hknpConstraint* constraints,
    const hkArray<hknpIslandId, hkContainerHeapAllocator>& activatedIslandIds)
{
    int i = m_numActive;
    int end = m_size;
    int numIds = activatedIslandIds.getSize();
    int j = 0;
    while (i < end && j < numIds)
    {
        unsigned short h = activatedIslandIds[j].m_value;
        while (i < end && (*this)[i].m_islandId < h)
        {
            i++;
        }
        while (i < end && (*this)[i].m_islandId == activatedIslandIds[j].m_value)
        {
            ConstraintState& s = (*this)[i];
            const hknpConstraint& c = constraints[s.m_constraintIndex];
            unsigned char* flags = world->m_bodyManager.m_bodyFlags;
                                    i++;
            s.m_sortKey = sortKeyFor((flags[c.m_bodyIdB] + 1) & 0xff, (flags[c.m_bodyIdA] + 1) & 0xff);
            s.m_islandId = 0xffff;
            m_numReactivated++;
        }
        if (i < end)
        {
            unsigned short cur = (*this)[i].m_islandId;
            while (j < numIds && cur > activatedIslandIds[j].m_value)
            {
                j++;
            }
        }
    }

    beginTimer("TtSort");
    hkAlgorithm_explicitStackQuickSort(&(*this)[m_numActive], m_size - m_numActive, 0);
    beginTimer(string_92);
}
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintStates_sortReactivated

// @f4 0x1418f74b0
namespace ns_hknpConstraintAtomSolverSetup_ConstraintGroups_init {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long tlsIndex);

extern const char string_92[];  // "Et"
extern const char string_1561[];  // "TtSort"
extern unsigned hkMonitorStream_m_instance;

class hkBlockStreamAllocator;
class hknpModifierManager;
class hknpSimulation;

// The space splitter's link array holds the number of links at offset 0x20.
class hknpSpaceSplitter : public hkReferencedObject
{
public:
    int getNumLinks() const { return m_links.getSize(); }

private:
    enum SpaceSplitterType : int;
    struct Link;
    SpaceSplitterType m_type;
    int m_numCells;
    hkArray<Link> m_links;
};

// Only the world fields through m_spaceSplitter are needed here.
class hknpWorld : public hkReferencedObject
{
public:
    std::aligned_storage<200, 8>::type m_bodyManager;
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
};

class hkpConstraintData;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

// The solver cost reads the atom and result counts near the end of a constraint.
struct hknpConstraint
{
    char pad0[0x22];
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    hkpConstraintRuntime* m_runtime;
    unsigned __int64 m_userData;
};
static_assert(sizeof(hknpConstraint) == 56, "constraint size");

namespace hknpConstraintAtomSolverSetup
{
    struct ConstraintState
    {
        unsigned short m_flags;
        unsigned short m_linkIndex;
        unsigned int m_constraintId;
    };

    struct ConstraintStates : hkArray<ConstraintState>
    {
        int m_numActive;
        int m_numReactivated;
    };

    struct ConstraintGroup
    {
        int m_firstStateIndex;
        int m_lastStateIndex;
        int m_cost;
    };

    struct SortConstraintGroup
    {
        bool operator()(const ConstraintGroup& lhs, const ConstraintGroup& rhs) const;
    };

    struct ConstraintGroups : hkArray<ConstraintGroup, hkContainerHeapAllocator>
    {
        void init(hknpWorld* world, const ConstraintStates& states, int firstIndex, int lastIndex,
                  const hknpConstraint* constraints);  // src: PC_PDB_2019 0x1418f74b0
    };
}

namespace hkAlgorithm
{
    template <typename T, typename COMPARE>
    void explicitStackQuickSort(T* elems, int numElems, COMPARE compare);
}

using namespace hknpConstraintAtomSolverSetup;

void ConstraintGroups::init(hknpWorld* world, const ConstraintStates& states, int firstIndex, int lastIndex,
                            const hknpConstraint* constraints)
{
    clear();
    reserve(world->m_spaceSplitter->getNumLinks());

    int currLinkIdx = -1;
    int currLinkCost = 0;
    int currLinkFirstIndex = firstIndex;

    for (int i = firstIndex; i <= lastIndex; ++i)
    {
        if (states[i].m_linkIndex != currLinkIdx && currLinkIdx != -1)
        {
            int oldSize = m_size;
            m_size = oldSize + 1;
            ConstraintGroup* __restrict group = m_data + oldSize;
            group->m_firstStateIndex = currLinkFirstIndex;
            group->m_cost = currLinkCost;
            currLinkCost = 0;
            currLinkFirstIndex = i;
            group->m_lastStateIndex = i - 1;
        }
        currLinkIdx = states[i].m_linkIndex;
        const hknpConstraint& constraint = constraints[states[i].m_constraintId];
        int cost = (constraint.m_sizeOfSchemas + constraint.m_numSolverResults + constraint.m_numSolverElemTemps) / 16;
        currLinkCost += hkMath::max2(1, cost);
    }

    if (currLinkCost != 0)
    {
        ConstraintGroup& group = expandByUnchecked(1)[0];
        group.m_firstStateIndex = currLinkFirstIndex;
        group.m_lastStateIndex = lastIndex;
        group.m_cost = currLinkCost;
    }

    unsigned long slotID = hkMonitorStream_m_instance;
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(slotID);
    unsigned __int64 cursor = pValue[1];
    if (cursor < pValue[3])
    {
        *(unsigned __int64*)cursor = (unsigned __int64)string_1561;
        *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
        pValue[1] = cursor + 16;
    }

    hkAlgorithm::explicitStackQuickSort<ConstraintGroup, SortConstraintGroup>(m_data, m_size, SortConstraintGroup());

    slotID = hkMonitorStream_m_instance;
    pValue = (unsigned __int64*)TlsGetValue(slotID);
    cursor = pValue[1];
    if (cursor < pValue[3])
    {
        *(unsigned __int64*)cursor = (unsigned __int64)string_92;
        *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
        pValue[1] = cursor + 16;
    }
}
}   // namespace ns_hknpConstraintAtomSolverSetup_ConstraintGroups_init

// @f4 0x1418f76b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConstraintAtomSolverSetup_setupConstraintStepInfo {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setupConstraintStepInfo@hknpConstraintAtomSolverSetup@@YAXAEBUhknpSolverInfo@@PEIAVhkpConstraintQueryStepInfo@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/ConstraintAtom/hknpConstraintAtomSolverSetup.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
struct hknpSolverInfo;
class hkpConstraintQueryStepInfo;
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
class hkpConstraintQueryStepInfo
{
public:
	hkPadSpu<float> m_subStepDeltaTime;
	hkPadSpu<float> m_microStepDeltaTime;
	hkPadSpu<float> m_subStepInvDeltaTime;
	hkPadSpu<float> m_frameDeltaTime;
	hkPadSpu<float> m_frameInvDeltaTime;
	hkPadSpu<float> m_invNumSteps;
	hkPadSpu<float> m_invNumStepsTimesMicroSteps;
	hkPadSpu<float> m_maxConstraintViolationSqrd;
	hkPadSpu<float> m_rhsFactor;
	hkPadSpu<float> m_virtMassFactor;
	hkPadSpu<float> m_frictionRhsFactor;
	unsigned char pad_002c[0x4];
};
namespace hknpConstraintAtomSolverSetup {
	void setupConstraintStepInfo(hknpSolverInfo const & solverInfo, hkpConstraintQueryStepInfo * __restrict inOut);
}
namespace hknpConstraintAtomSolverSetup {
void setupConstraintStepInfo(hknpSolverInfo const & solverInfo, hkpConstraintQueryStepInfo * __restrict inOut)
{
	inOut->m_subStepDeltaTime = solverInfo.m_subStepDeltaTime.getReal();
	inOut->m_microStepDeltaTime = solverInfo.m_subStepDeltaTime.getReal() * solverInfo.m_invNumMicroSteps;
	inOut->m_subStepInvDeltaTime = solverInfo.m_subStepInvDeltaTime.getReal();
	inOut->m_frameDeltaTime = solverInfo.m_deltaTime.getReal();
	inOut->m_frameInvDeltaTime = solverInfo.m_invDeltaTime.getReal();
	inOut->m_invNumSteps = solverInfo.m_invNumSteps;
	inOut->m_invNumStepsTimesMicroSteps = solverInfo.m_invNumSteps * (float)solverInfo.m_numMicroSteps;
	inOut->m_maxConstraintViolationSqrd = 3.40282e+38f;
	inOut->m_rhsFactor = solverInfo.m_rhsFactor.getReal();
	inOut->m_virtMassFactor = solverInfo.m_damping.getReal();
	inOut->m_frictionRhsFactor = solverInfo.m_frictionRhsFactor.getReal();
}
}
}   // namespace ns_hknpConstraintAtomSolverSetup_setupConstraintStepInfo
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418f9040
namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_reserve {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418f9040
{
    uint32_t value;
};

struct HashTable_1418f9040
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f9040* hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_reserve(HashTable_1418f9040* table, HashSlot_1418f9040* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, key, (HashTable_1418f6390*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_reserve

// @f4 0x1418f9090
namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_setSize_hkMemoryAllocator_int {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418f9090
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_setSize_hkMemoryAllocator_int

// @f4 0x1418f90f0
namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_setSize_hknpConstraintAtomSolverSetup {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x1418f90f0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintState
    {
        unsigned short   m_islandIndex;
        unsigned short   m_linkIndex;
        hknpConstraintId m_constraintId;
    };
};

template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize(hkMemoryAllocator& alloc, int n, hknpConstraintAtomSolverSetup::ConstraintState const& fill);
}   // namespace ns_hkArrayBase_hknpConstraintAtomSolverSetup_ConstraintState_setSize_hknpConstraintAtomSolverSetup

// @f4 0x1418f91d0
namespace ns_hkArray_clearAndDeallocate_hknpConstraintAtomSolverSetup {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f91d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpConstraintAtomSolverSetup

// @f4 0x1418f9380
namespace ns_hkArray_reserve_hknpConstraintAtomSolverSetup {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418f9380
{
    uint32_t value;
};

struct HashTable_1418f9380
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f9380* hkArray_reserve_hknpConstraintAtomSolverSetup(HashTable_1418f9380* table, HashSlot_1418f9380* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable_1418f6390*)table, capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hknpConstraintAtomSolverSetup

// @f4 0x1418f93e0
namespace ns_hkArray_reserve_hknpConstraintAtomSolverSetup_2 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot* hkArray_reserve_hknpConstraintAtomSolverSetup_2(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, &hkContainerTempAllocator_s_alloc, (HashTable_1418f6390*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hknpConstraintAtomSolverSetup_2

// @f4 0x1418f9490
namespace ns_hkArray_setSize_hknpConstraintAtomSolverSetup {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1418f9490 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418f9490
template <>
void hkArray<Elem, Alloc_1418f9490>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1418f9490::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hknpConstraintAtomSolverSetup

// @f4 0x1418f94f0
namespace ns_hkArray_setSize_int_hknpConstraintAtomSolverSetup_ConstraintState {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerTempAllocator { hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    static void constructWithCopy(T* t, int n, const T& tcopy) { for (int i = 0; i < n; ++i) { t[i] = tcopy; } }
    __forceinline hkResult _reserve(hkMemoryAllocator& a, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(a, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    __forceinline void _setSize(hkMemoryAllocator& a, int n, const T& fill) {
        _reserve(a, n);
        const int numToAdd = n - m_size;
        constructWithCopy(m_data + m_size, numToAdd, fill);
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int size, const T& fill);
};
template <typename T, T INVALID, typename D>
struct hkHandle { hkHandle& operator=(const hkHandle& o) { m_value = o.m_value; return *this; } T m_value; };
struct hknpConstraintIdDiscriminant;
class hknpConstraintAtomSolverSetup { public: struct ConstraintState { unsigned short m_islandIndex; unsigned short m_linkIndex; hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId; }; };
typedef hknpConstraintAtomSolverSetup::ConstraintState CState;

// src: PC_PDB_2019 0x1418f94f0
template <>
void hkArray<CState, hkContainerTempAllocator>::setSize(int size, const CState& fill)
{
    hkArrayBase<CState>::_setSize(hkContainerTempAllocator().get(this), size, fill);
}
}   // namespace ns_hkArray_setSize_int_hknpConstraintAtomSolverSetup_ConstraintState
