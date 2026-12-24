// Functions of Havok/physics/physics/dynamics/simulation/singlethreaded/hknpSingleThreadedSimulation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141777020
namespace ns_hknpWorld_getNumConstraints {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_pad_0000[8];
};

class hknpConstraintManager
{
public:
    unsigned char m_pad_0000[0x20];         // +0x00
    unsigned int m_numConstraints;          // +0x20
};

class hknpWorld
{
public:
    unsigned int getNumConstraints() const;

    unsigned char m_pad_0000[0x120];                        // +0x000
    hknpConstraintManager m_constraintManager;              // +0x120
    unsigned char m_pad_0150[0x690 - 0x144];                // +0x144
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // +0x690
};

// src: PC_PDB_2019 0x141777020
namespace
{
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireReadAccess(); }
    ~ReadAccess() { m_rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

unsigned int hknpWorld::getNumConstraints() const
{
    ReadAccess kAccess(m_threadSafetyCheck);

    return m_constraintManager.m_numConstraints;
}
}   // namespace ns_hknpWorld_getNumConstraints
