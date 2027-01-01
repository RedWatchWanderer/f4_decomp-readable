// Functions of Havok/physics/physics/dynamics/modifier/eventcreators/constraintforce/hknpConstraintForceEventCreator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "hknpCollisionTypes.h"
#include "types/hknpShapeTagCodec.h"
#include "types/hknpDeactivationStepInfo.h"
#include "types/hknpSpaceSplitterData.h"
#include "types/hkThreadLocalBlockStreamAllocator.h"
#include "types/hkBlockStreamAllocator.h"

// @f4 0x141789080  Havok/physics/physics/dynamics/modifier/eventcreators/constraintforce/hknpConstraintForceEventCreator.cpp:18
struct hkBlockStreamCommandWriter
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void exec(void* command);
};

struct Object
{
    uint16_t m_sizePaddedTo16;
    uint16_t unk02;
    uint16_t m_secondaryType;
    uint16_t unk06;
    uint32_t m_constraintId;
};

class hknpWorld;
class hknpDeactivationThreadData;
class hknpSolverStepInfo;

void hknpConstraintForceEventCreator_postConstraintExport(void* unused, hknpSimulationThreadContext* tl, uint32_t* input)
{
    hkBlockStreamCommandWriter* target = tl->m_commandWriter;
    Object event;
    event.unk02 = 0x0300;
    event.m_secondaryType = 0x0015;
    event.m_sizePaddedTo16 = 0x10;
    event.m_constraintId = *input;
    target->exec(&event);
}
