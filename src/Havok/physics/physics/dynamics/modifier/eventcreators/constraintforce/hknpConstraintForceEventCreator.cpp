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

// @f4 0x141789080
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
    uint16_t type;
    uint16_t unk02;
    uint16_t unk04;
    uint16_t unk06;
    uint32_t value;
};

class hknpWorld;
class hknpDeactivationThreadData;
class hknpSolverStepInfo;

void hknpConstraintForceEventCreator_postConstraintExport(void* unused, hknpSimulationThreadContext* context, uint32_t* valuePtr)
{
    hkBlockStreamCommandWriter* target = context->m_commandWriter;
    Object command;
    command.unk02 = 0x0300;
    command.unk04 = 0x0015;
    command.type = 0x10;
    command.value = *valuePtr;
    target->exec(&command);
}
