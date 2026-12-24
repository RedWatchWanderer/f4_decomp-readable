// Functions of Havok/physics/physics/dynamics/solver/hknpSolverData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x1418f5130
namespace ns_hknpSingleThreadedSolverData_ctor {
struct SolverData
{
    const void* vtable;
};

extern const char hknpSingleThreadedSolverData_vftable;

void hknpSolverData_ctor(SolverData* self, void* arg2, void* arg3, void* arg4, int arg5, int arg6, int arg7);

SolverData* hknpSingleThreadedSolverData_ctor(SolverData* self, void* arg2, void* arg3, void* arg4)
{
    hknpSolverData_ctor(self, arg2, arg3, arg4, 1, 1, 1);
    self->vtable = &hknpSingleThreadedSolverData_vftable;
    return self;
}
}   // namespace ns_hknpSingleThreadedSolverData_ctor

// @f4 0x1418f52b0
namespace ns_hknpMxContactJacobianBase_1_copyFrom_1 {
void hkString_memCpy(void* destination, const void* source, int byteCount);

namespace hknpContactJacobianTypes
{
// src: HeaderData layout from symbols, member names inferred from the manifold copy.
struct HeaderData
{
    uint32_t m_bodyIdA;
    uint32_t m_bodyIdB;
    uint32_t m_motionIdA;
    uint32_t m_motionIdB;
    uint32_t m_shapeKeyA;
    uint32_t m_shapeKeyB;
    uint8_t m_solverFlags;
    uint8_t m_manifoldType;
    uint8_t m_materialFlags;
    uint8_t m_contactFlags;
    uint8_t m_numContactPoints;
    uint8_t m_solverPriority;
    uint8_t m_bodyFlagsA;
    uint8_t m_bodyFlagsB;
    uint32_t m_materialIdA;
    uint32_t m_materialIdB;
    const void* m_collisionCache;

    // Q14: Copy the header members in declaration order.
    HeaderData& operator=(const HeaderData& source)
    {
        m_bodyIdA = source.m_bodyIdA;
        m_bodyIdB = source.m_bodyIdB;
        m_motionIdA = source.m_motionIdA;
        m_motionIdB = source.m_motionIdB;
        m_shapeKeyA = source.m_shapeKeyA;
        m_shapeKeyB = source.m_shapeKeyB;
        m_solverFlags = source.m_solverFlags;
        m_manifoldType = source.m_manifoldType;
        m_materialFlags = source.m_materialFlags;
        m_contactFlags = source.m_contactFlags;
        m_numContactPoints = source.m_numContactPoints;
        m_solverPriority = source.m_solverPriority;
        m_bodyFlagsA = source.m_bodyFlagsA;
        m_bodyFlagsB = source.m_bodyFlagsB;
        m_materialIdA = source.m_materialIdA;
        m_materialIdB = source.m_materialIdB;
        m_collisionCache = source.m_collisionCache;
        return *this;
    }
};

// src: ContactPointData layout inferred from the aligned Jacobian and scalar contact data.
template <int NumManifolds>
struct ContactPointData
{
    hkVector4f m_angular[NumManifolds];
    float m_effectiveMass[NumManifolds];
    float m_rhs[NumManifolds];

    // src: Copy one manifold's contact point values.
    void copyFrom(const ContactPointData& source, int srcManifoldIdx, int dstManifoldIdx)
    {
        float* dstRhs = m_rhs + dstManifoldIdx;
        // Q14: Copy effective mass as one word before updating the other lanes.
        hkString::memCpy4(m_effectiveMass + dstManifoldIdx,
                          source.m_effectiveMass + srcManifoldIdx, 1);
        *dstRhs = source.m_rhs[srcManifoldIdx];
        hkString_memCpy(&m_angular[dstManifoldIdx], &source.m_angular[srcManifoldIdx],
                      sizeof(hkVector4f));
    }
};
}

// src: Friction Jacobian size and aligned vector storage.
struct hknpContactFrictionJacobian
{
    hkVector4f m_solverVectors[7];
};

// src: PC_PDB_2019 0x1418f52b0
template <int NumManifolds>
struct hknpMxContactJacobianBase
{
    hknpContactJacobianTypes::HeaderData m_manifoldData[NumManifolds];
    uint8_t m_disableNegImpulseClip;
    uint8_t m_useIncreasedIterations;
    uint8_t m_maxNumContactPoints;
    uint8_t m_executeLastIterationOnly;
    float m_maxImpulsePerStep[NumManifolds];
    __declspec(align(16)) float m_massChangerData[NumManifolds];
    hkVector4f m_linear0[NumManifolds];
    hknpContactJacobianTypes::ContactPointData<NumManifolds> m_contactPointData[4];
    hknpContactFrictionJacobian m_friction[NumManifolds];

    template <int SrcNumManifolds>
    void copyFrom(const hknpMxContactJacobianBase<SrcNumManifolds>& srcJac,
                  int srcManifoldIdx, int dstManifoldIdx);
};

// src: PC_PDB_2019 0x1418f52b0
template <>
template <>
void hknpMxContactJacobianBase<1>::copyFrom<1>(const hknpMxContactJacobianBase<1>& srcJac,
                                              int srcManifoldIdx, int dstManifoldIdx)
{
    m_manifoldData[dstManifoldIdx] = srcJac.m_manifoldData[srcManifoldIdx];

    const uint8_t clearMask = static_cast<uint8_t>(~(1 << dstManifoldIdx));
    m_disableNegImpulseClip &= clearMask;
    m_useIncreasedIterations &= clearMask;
    m_disableNegImpulseClip |= static_cast<uint8_t>(
        ((srcJac.m_disableNegImpulseClip >> srcManifoldIdx) & 1) << dstManifoldIdx);
    m_useIncreasedIterations |= static_cast<uint8_t>(
        ((srcJac.m_useIncreasedIterations >> srcManifoldIdx) & 1) << dstManifoldIdx);

    m_maxImpulsePerStep[dstManifoldIdx] = srcJac.m_maxImpulsePerStep[srcManifoldIdx];
    m_massChangerData[dstManifoldIdx] = srcJac.m_massChangerData[srcManifoldIdx];
    m_linear0[dstManifoldIdx] = srcJac.m_linear0[srcManifoldIdx];
    hkString::memCpy16(&m_friction[dstManifoldIdx], &srcJac.m_friction[srcManifoldIdx],
                       sizeof(hknpContactFrictionJacobian) / 16);

    const uint8_t srcPointCount = srcJac.m_manifoldData[srcManifoldIdx].m_numContactPoints;
    m_maxNumContactPoints = hkMath::max2(m_maxNumContactPoints, srcPointCount);

    for (int i = 0; i < 4; i++)
    {
        hknpContactJacobianTypes::ContactPointData<1>& d = m_contactPointData[i];
        const hknpContactJacobianTypes::ContactPointData<1>& s = srcJac.m_contactPointData[i];
        hkString::memCpy4(d.m_effectiveMass + dstManifoldIdx, s.m_effectiveMass + srcManifoldIdx, 1);
        d.m_rhs[dstManifoldIdx] = s.m_rhs[srcManifoldIdx];
        hkString_memCpy(&d.m_angular[dstManifoldIdx], &s.m_angular[srcManifoldIdx], sizeof(hkVector4f));
    }
}
}   // namespace ns_hknpMxContactJacobianBase_1_copyFrom_1

// @f4 0x1418f54e0
namespace ns_hkArrayUtil_destruct_hknpSolverData_ThreadData {
// src: PC_PDB_2019 0x0x
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}
namespace hknpSolverData
{
	class ThreadData
	{
	public:
		~ThreadData();

		char m_pad[0x500];
	};
}

struct Elem
{
	hknpSolverData::ThreadData m_data;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hknpSolverData_ThreadData

// @f4 0x1418f5820
namespace ns_hkArray_hknpSolverData_ThreadData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1418f5820
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpSolverData
{
	class ThreadData
	{
	public:
		~ThreadData();

		char m_pad[1280];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1418f5820
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hknpSolverData::ThreadData, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hknpSolverData_ThreadData_hkContainerHeapAllocator_dtor

// @f4 0x1418f58b0
namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f58b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpCsAtomJacRange_hkContainerHeapAllocator_dtor

// @f4 0x1418f5910
namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_dtor_hknpSolverData {
// src: PC_PDB_2019 0x1418f5910
// Destructor of the contact jacobian range array used by the solver data: it empties the array and
// gives the element block back to the heap allocator that serves Havok containers.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);                // +0x08
    virtual void blockFree(void* memory, int numBytes);    // +0x10
    virtual void* bufAlloc(int& reqSizeInOut);             // +0x18
    virtual void bufFree(void* memory, int numBytes);      // +0x20
};

struct hkContainerHeapAllocator
{
    // The allocator that serves containers out of the process heap.
    class Allocator : public hkMemoryAllocator
    {
    public:
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* memory, int numBytes);
        virtual void* bufAlloc(int& reqSizeInOut);
        virtual void bufFree(void* memory, int numBytes);
    };

    static hkMemoryAllocator& getAllocator();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // the heap container allocator

inline hkMemoryAllocator& hkContainerHeapAllocator::getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// One contact jacobian range of the constraint solver; the layout is not used here, only its size.
class hknpCsContactJacRange
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

template <typename T>
class hkArrayBase
{
public:
    T* m_data;               // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // Empties the array and releases its element block.
    ~hkArray();
};

template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray()
{
    int capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        Allocator::getAllocator().bufFree(this->m_data,
                                          (capacityAndFlags & 0x3fffffff) * sizeof(T));
    }
    this->m_data = 0;
    this->m_capacityAndFlags = (int)0x80000000;
}

template hkArray<hknpCsContactJacRange, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpCsContactJacRange_hkContainerHeapAllocator_dtor_hknpSolverData

// @f4 0x1418f5a10
namespace ns_hknpGrid_hknpCsAtomJacRange_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f5a10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpGrid_hknpCsAtomJacRange_dtor

// @f4 0x1418f5a70
namespace ns_hknpGrid_hknpCsContactJacRange_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f5a70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[10];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpGrid_hknpCsContactJacRange_dtor

// @f4 0x1418f5c40
namespace ns_hknpCdPairStream_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hknpCdPairStream_dtor(Object* apArg1)
{
    int value = apArg1->m2c;
    apArg1->m28 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value & 0x3fffffff) * 8);
    }
    apArg1->m20 = 0;
    apArg1->m2c = 0x80000000;
}
}   // namespace ns_hknpCdPairStream_dtor

// @f4 0x1418f5cb0
namespace ns_hknpCsAtomJacGrid_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f5cb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpCsAtomJacGrid_dtor

// @f4 0x1418f5d10
namespace ns_hknpCsContactJacGrid_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418f5d10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[10];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hknpCsContactJacGrid_dtor

// @f4 0x1418f5f40
namespace ns_hknpSolverData_ThreadData_operator_delete {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct ThreadContext
{
    uint64_t unk00[0xb];
    void* unk58;
};

struct AllocatorObject
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, unsigned int size);
};

void hknpSolverData_ThreadData_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        AllocatorObject* allocator = (AllocatorObject*)context->unk58;
        allocator->unk10(object, 0x500);
    }
}
}   // namespace ns_hknpSolverData_ThreadData_operator_delete

// @f4 0x1418f5f80
namespace ns_hknpSingleThreadedSolverData_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpSingleThreadedSolverData_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x160));
  }
  return;
}
}   // namespace ns_hknpSingleThreadedSolverData_operator_delete

// @f4 0x1418f5fc0
namespace ns_hknpSolverData_operator_delete {
// src: PC_PDB_2019 0x1418f5fc0
// Returns a solver data block to the heap allocator owned by the thread's memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);              // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);   // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hknpSolverData
{
public:
    static void operator delete(void* p, unsigned __int64 size);
};

// The solver data block is 352 bytes (the recorded size of the class).
void hknpSolverData::operator delete(void* p, unsigned __int64)
{
    if (p)
        hkMemoryRouter::getInstance().heap().blockFree(p, 352);
}
}   // namespace ns_hknpSolverData_operator_delete
