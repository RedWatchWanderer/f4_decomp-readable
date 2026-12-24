// Functions of Havok/physics/internal/dynamics/solver/constraintatom/hknpConstraintAtomSolverSetup in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1418f83f0
namespace ns_hknpConstraintAtomSolverSetup_buildJacobianMt {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get();
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

template <class T, class A>
class hkArray
{
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            A::get().bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T));
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpSimulationThreadContext;
class hknpWorld;
class hknpConstraint;
class hknpCsAtomJacGrid;
class hknpCdPairStream;
template <class T> class hkBlockStream;

namespace hknpConstraintAtomSolverSetup
{
    struct ConstraintState { void* p; };

    struct ConstraintStates : public hkArray<ConstraintState, hkContainerHeapAllocator>
    {
        ConstraintStates();
        char m_pad[8];
        void init(const hknpWorld* world, const hknpConstraint* constraint, int numSteps);
    };

    void buildJacobiansMt(const hknpSimulationThreadContext& tl, hknpWorld* world, hknpConstraint* constraint,
                          const hkArray<ConstraintState, hkContainerHeapAllocator>& states, int first, int last,
                          hknpCsAtomJacGrid& grid, hkBlockStream<unsigned char>* stream,
                          hkBlockStream<unsigned char>* tempsStream, hknpCdPairStream* activeStream);

    void buildJacobianMt(const hknpSimulationThreadContext& tl, hknpWorld* world, hknpConstraint* constraint,
                         hknpCsAtomJacGrid& grid, hkBlockStream<unsigned char>* stream,
                         hkBlockStream<unsigned char>* tempsStream, hknpCdPairStream* activeStream);
}

// src: PC_PDB_2019 0x1418f83f0
void hknpConstraintAtomSolverSetup::buildJacobianMt(const hknpSimulationThreadContext& tl, hknpWorld* world, hknpConstraint* constraint,
                                                    hknpCsAtomJacGrid& grid, hkBlockStream<unsigned char>* stream,
                                                    hkBlockStream<unsigned char>* tempsStream, hknpCdPairStream* activeStream)
{
    ConstraintStates states;
    states.init(world, constraint, 1);
    buildJacobiansMt(tl, world, constraint, states, 0, states.m_size - 1, grid, stream, tempsStream, activeStream);
}
}   // namespace ns_hknpConstraintAtomSolverSetup_buildJacobianMt
